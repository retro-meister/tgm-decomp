/* libgpu's kanji print streams (KanjiFntOpen, KanjiFntPrint, KanjiFntFlush,
 * KanjiFntClose), which PsyZ does not have. The Japanese "how to play" demo
 * text goes through them.
 *
 * Written from the library copy in MAIN.BIN (0x8005771C-0x800581A4) and does
 * what it does: each flush turns the text into 16x15 glyphs from the kanji
 * ROM font, packs them into one 4-bit texture at (dx, dy) sixteen to a row,
 * and draws one textured quad per character, over a black box when the
 * stream was opened with isbg. ASCII is drawn with the full-width glyphs.
 *
 * The glyphs come from the board BIOS's font (Krom2RawAdd, pointed at the
 * BIOS by PortKanjiSetBios). */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include <psyz.h>
#include <libapi.h>
#include <libgpu.h>
#include <psyz/system.h>

#include "port.h"

#define MAX_STREAMS 4
#define POOL_SIZE 1024
#define MAX_GLYPHS 256
#define GLYPH_BYTES 30
#define BIOS_FONT 0x66000

typedef struct {
    TILE bg;
    int isbg;
    OT_TYPE ot;
    int capacity;
    POLY_FT4* prims;
    char* text;
    int len;
    int dx, dy;
} KanjiStream;

static KanjiStream streams[MAX_STREAMS];
static POLY_FT4 prim_pool[POOL_SIZE];
static char text_pool[POOL_SIZE * 2];
static int stream_count;
static int current;
static int pool_used;

static unsigned char glyph_bits[MAX_GLYPHS][32];
static struct {
    int x, y, u, v;
} glyph_pos[MAX_GLYPHS];
static int glyph_count;
static u_short tpage, clut;

static u_short clut_data[16] = {0x0000, 0xFFFF};

void PortKanjiSetBios(const unsigned char* bios) {
    Psyz_SetKromFont(bios + BIOS_FONT);
}

/* Half-width ASCII to the full-width Shift-JIS character (hankanjitrans). */
static unsigned short FullWidth(unsigned char c) {
    static const unsigned short punct[] = {
        0x8140, 0x8149, 0x8168, 0x8194, 0x8190, 0x8193, 0x8195,
        0x8166, 0x8169, 0x816A, 0x8196, 0x817B, 0x8143, 0x817C,
        0x8144, 0x815E, 0x8146, 0x8147, 0x8171, 0x8181, 0x8172,
        0x8148, 0x8197, 0x816D, 0x818F, 0x816E, 0x814F, 0x8151,
        0x8165, 0x816F, 0x8162, 0x8170, 0x8150,
    };

    if (c >= 0x20 && c <= 0x2F) {
        return punct[c - 0x20];
    }
    if (c >= '0' && c <= '9') {
        return 0x824F + c - '0';
    }
    if (c >= 0x3A && c <= 0x40) {
        return punct[c - 0x3A + 16];
    }
    if (c >= 'A' && c <= 'Z') {
        return 0x8260 + c - 'A';
    }
    if (c >= 0x5B && c <= 0x60) {
        return punct[c - 0x5B + 23];
    }
    if (c >= 'a' && c <= 'z') {
        return 0x8281 + c - 'a';
    }
    if (c >= 0x7B && c <= 0x7E) {
        return punct[c - 0x7B + 29];
    }
    fprintf(stderr, "bad hankaku code 0x%x\n", c);
    return 0;
}

/* Copies the glyph for the character at s into the next slot. */
static int AddGlyph(const unsigned char* s) {
    unsigned short code;
    const unsigned char* font;
    int n = glyph_count;

    if (s[0] >= 0x81 && s[0] <= 0x98) {
        code = s[0] << 8 | s[1];
    } else {
        code = FullWidth(s[0]);
        if (code == 0) {
            return -1;
        }
    }
    if (!((code >= 0x8140 && code <= 0x84BE) ||
          (code >= 0x889F && code <= 0x9872))) {
        fprintf(stderr, "bad sjis code 0x%x\n", code);
        return -1;
    }
    if (n >= MAX_GLYPHS) {
        return -1;
    }
    font = (const unsigned char*)Krom2RawAdd(code);
    memcpy(glyph_bits[n], font, GLYPH_BYTES);
    glyph_pos[n].u = (n % 16) * 16;
    glyph_pos[n].v = (n / 16) * 16;
    return 0;
}

/* Packs the glyphs into a 4-bit texture, 16 glyphs to a row, one pixel per
 * font bit (left pixel = high bit), and loads it at (x, y). */
static void LoadGlyphs(int x, int y) {
    static u_short image[16 * 16 * MAX_GLYPHS / 4];
    int cols = glyph_count < 16 ? glyph_count % 16 + 1 : 16;
    int rows = glyph_count / 16 + 1;
    int stride = cols * 4;
    int r, line, col, half, bit;

    memset(image, 0, sizeof(image));
    for (r = 0; r < rows; r++) {
        for (line = 0; line < 16; line++) {
            for (col = 0; col < cols; col++) {
                int n = r * 16 + col;
                u_short* out = &image[(r * 16 + line) * stride + col * 4];

                if (n >= glyph_count) {
                    continue;
                }
                for (half = 0; half < 4; half++) {
                    unsigned char b = glyph_bits[n][line * 2 + half / 2];
                    int shift = half & 1 ? 3 : 7;
                    u_short v = 0;

                    for (bit = 0; bit < 4; bit++) {
                        v |= ((b >> (shift - bit)) & 1) << (bit * 4);
                    }
                    out[half] = v;
                }
            }
        }
    }
    tpage = LoadTPage((u_long*)image, 0, 0, x, y, cols * 16, rows * 16);
}

int KanjiFntOpen(int x, int y, int w, int h, int dx, int dy, int cx, int cy,
                 int isbg, int n) {
    KanjiStream* st;
    int i;

    memset(glyph_bits, 0, sizeof(glyph_bits));
    DrawSync(0);
    clut = LoadClut2((u_long*)clut_data, cx, cy);
    if (stream_count >= MAX_STREAMS) {
        return -1;
    }
    st = &streams[stream_count];
    memset(st, 0, sizeof(*st));
    if (stream_count == 0) {
        pool_used = 0;
    }
    if (pool_used + n >= POOL_SIZE) {
        return -1;
    }
    if (isbg) {
        SetTile(&st->bg);
        setRGB0(&st->bg, 0, 0, 0);
        st->isbg = 1;
    }
    setXY0(&st->bg, x, y);
    setWH(&st->bg, w, h);
    st->text = &text_pool[pool_used * 2];
    st->capacity = n;
    st->prims = &prim_pool[pool_used];
    st->len = 0;
    st->text[0] = 0;
    st->dx = dx;
    st->dy = dy;
    for (i = 0; i < n; i++) {
        SetPolyFT4(&st->prims[i]);
        SetShadeTex(&st->prims[i], 1);
        st->prims[i].clut = clut;
    }
    pool_used += n;
    return stream_count++;
}

void KanjiFntClose(int id) {
    (void)id;
    glyph_count = 0;
    current = 0;
    stream_count = 0;
}

int KanjiFntPrint(int id, const char* fmt, ...) {
    KanjiStream* st;
    va_list ap;
    int room, n;

    if (id < 0 || id >= stream_count) {
        id = current;
    }
    st = &streams[id];
    if (st->text == NULL) {
        return -1;
    }
    room = st->capacity * 2 - st->len;
    if (room <= 1) {
        return st->len;
    }
    va_start(ap, fmt);
    n = vsnprintf(st->text + st->len, room, fmt, ap);
    va_end(ap);
    if (n > 0) {
        st->len += n < room ? n : room - 1;
    }
    return st->len;
}

u_long* KanjiFntFlush(int id) {
    KanjiStream* st;
    const unsigned char* s;
    int x, y, xend, yend, left;
    int count, proportional = 0;
    int i;

    if (id < 0 || id >= stream_count) {
        id = current;
        if (streams[id].text == NULL) {
            return NULL;
        }
    }
    st = &streams[id];
    s = (const unsigned char*)st->text;
    count = st->capacity;
    left = st->bg.x0;
    x = left;
    y = st->bg.y0;
    xend = x + st->bg.w;
    yend = y + st->bg.h;
    glyph_count = 0;
    TermPrim(&st->ot);

    for (; *s != 0 && count != 0; s++, count--) {
        int newline = 0;

        if (*s == ' ') {
            x += 16;
            newline = x >= xend;
        } else if (*s == '\t') {
            x += 64;
            newline = x >= xend;
        } else if (*s == '\n') {
            newline = 1;
        } else if (*s == '~') {
            if (s[1] == 'p') {
                proportional = 1;
                s++;
            }
            continue;
        } else {
            int wide = *s >= 0x81 && *s <= 0x98;

            if (!wide && (*s < 0x20 || *s >= 0x7F)) {
                return NULL;
            }
            if (AddGlyph(s) < 0) {
                return NULL;
            }
            s += wide;
            glyph_pos[glyph_count].x = x;
            glyph_pos[glyph_count].y = y;
            glyph_count++;
            x += proportional && *s >= 'a' && *s <= 'z' ? 12 : 16;
            newline = x >= xend;
        }
        if (newline) {
            y += 16;
            x = left;
            if (y >= yend) {
                break;
            }
        }
    }

    LoadGlyphs(st->dx, st->dy);
    for (i = 0; i < glyph_count && i < st->capacity; i++) {
        POLY_FT4* p = &st->prims[i];
        int gx = glyph_pos[i].x, gy = glyph_pos[i].y;
        int u = glyph_pos[i].u, v = glyph_pos[i].v;

        p->tpage = tpage;
        setXY4(p, gx, gy, gx + 15, gy, gx, gy + 15, gx + 15, gy + 15);
        setUV4(p, u, v, u + 15, v, u, v + 15, u + 15, v + 15);
        AddPrim(&st->ot, p);
    }
    if (st->isbg) {
        AddPrim(&st->ot, &st->bg);
    }
    DrawOTag(&st->ot);
    st->len = 0;
    st->text[0] = 0;
    return (u_long*)&st->ot;
}

typedef struct {
    KanjiStream streams[MAX_STREAMS];
    POLY_FT4 prim_pool[POOL_SIZE];
    char text_pool[POOL_SIZE * 2];
    int stream_count;
    int current;
    int pool_used;
    unsigned char glyph_bits[MAX_GLYPHS][32];
    struct {
        int x, y, u, v;
    } glyph_pos[MAX_GLYPHS];
    int glyph_count;
    u_short tpage, clut;
} PortKanjiState;

size_t PortKanjiStateSize(void) { return sizeof(PortKanjiState); }

void PortKanjiSaveState(void* dst) {
    PortKanjiState* s = (PortKanjiState*)dst;
    memcpy(s->streams, streams, sizeof(streams));
    memcpy(s->prim_pool, prim_pool, sizeof(prim_pool));
    memcpy(s->text_pool, text_pool, sizeof(text_pool));
    s->stream_count = stream_count;
    s->current = current;
    s->pool_used = pool_used;
    memcpy(s->glyph_bits, glyph_bits, sizeof(glyph_bits));
    memcpy(s->glyph_pos, glyph_pos, sizeof(glyph_pos));
    s->glyph_count = glyph_count;
    s->tpage = tpage;
    s->clut = clut;
}

void PortKanjiLoadState(const void* src) {
    const PortKanjiState* s = (const PortKanjiState*)src;
    memcpy(streams, s->streams, sizeof(streams));
    memcpy(prim_pool, s->prim_pool, sizeof(prim_pool));
    memcpy(text_pool, s->text_pool, sizeof(text_pool));
    stream_count = s->stream_count;
    current = s->current;
    pool_used = s->pool_used;
    memcpy(glyph_bits, s->glyph_bits, sizeof(glyph_bits));
    memcpy(glyph_pos, s->glyph_pos, sizeof(glyph_pos));
    glyph_count = s->glyph_count;
    tpage = s->tpage;
    clut = s->clut;
}
