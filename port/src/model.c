/* The game's model renderer, func_80050BD0, hand-written GTE assembly in the
 * original (build/split/asm/game_04018c.s).
 *
 * A model is up to eight sections, always in this order: textured flat and
 * Gouraud triangles and quads, then untextured flat and Gouraud triangles and
 * quads. A section starts with a face count and the primitive's GPU code
 * size, and each face holds two copies of its primitive (one per frame
 * buffer, PS1 layout) followed by its vertices. For every face the original
 * transforms the vertices, drops it if the GTE saturated a screen coordinate
 * or the face points away, writes the screen positions into the primitive of
 * the current buffer and links it into the ordering table at OTZ / 2.
 *
 * Models come in two layouts in the port. Those loaded from the game data
 * (anything in the emulated RAM or hardware window) keep the PS1 layout with
 * its 32-bit tag; the port copies each visible face into a PsyZ primitive
 * taken from an arena per frame buffer, which is reset when the game clears
 * that buffer's ordering table (PortClearOTagR). Those the game builds itself
 * (the well, the pieces, the debris cubes) are C structs with PsyZ
 * primitives: wider and 8-aligned, behind an 8-byte section header, so the
 * faces are linked in place. */
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "game.h"
#include "port_hw.h"

#undef ClearOTagR

typedef struct {
    u16 id;       /* the u16 at +2 of the section header */
    u8 size;      /* primitive size in the model (PS1 layout), bytes */
    u8 stride;    /* bytes per face */
    u8 verts;     /* offset of vertex 0; the others follow 8 bytes apart */
    u8 quad;
    u8 xy[4];     /* offsets of x0..x3 in the primitive */
} Section;

static const Section sections[8] = {
    {0x24, 0x20, 0x60, 0x40, 0, {0x08, 0x10, 0x18}},       /* POLY_FT3 */
    {0x2C, 0x28, 0x78, 0x50, 1, {0x08, 0x10, 0x18, 0x20}}, /* POLY_FT4 */
    {0x34, 0x28, 0x80, 0x50, 0, {0x08, 0x14, 0x20}},       /* POLY_GT3 */
    {0x3C, 0x34, 0xA8, 0x68, 1, {0x08, 0x14, 0x20, 0x2C}}, /* POLY_GT4 */
    {0x20, 0x14, 0x4C, 0x2C, 0, {0x08, 0x0C, 0x10}},       /* POLY_F3 */
    {0x28, 0x18, 0x5C, 0x34, 1, {0x08, 0x0C, 0x10, 0x14}}, /* POLY_F4 */
    {0x30, 0x1C, 0x6C, 0x3C, 0, {0x08, 0x10, 0x18}},       /* POLY_G3 */
    {0x38, 0x24, 0x8C, 0x4C, 1, {0x08, 0x10, 0x18, 0x20}}, /* POLY_G4 */
};

/* A PsyZ primitive is the PS1 one with a wider tag: body offsets move by
 * this much. */
#define HOST_HEAD (offsetof(POLY_F3, r0) - 4)

#define ARENA_SIZE (1 << 20)
static unsigned char arena[2][ARENA_SIZE] __attribute__((aligned(16)));
static size_t arena_used[2];

static void *ArenaAlloc(int buf, size_t size) {
    static int warned;
    void *p;
    size = (size + 15) & ~(size_t)15;
    if (arena_used[buf] + size > ARENA_SIZE) {
        if (!warned) {
            warned = 1;
            fprintf(stderr, "[model] primitive arena full\n");
        }
        return NULL;
    }
    p = &arena[buf][arena_used[buf]];
    arena_used[buf] += size;
    return p;
}

void PortClearOTagR(OT_TYPE *ot, s32 n) {
    DB *db = DB_BUF;
    if (ot == db[0].ot) {
        arena_used[0] = 0;
    } else if (ot == db[1].ot) {
        arena_used[1] = 0;
    }
    ClearOTagR(ot, n);
}

static void Link(OT_TYPE *ot, s32 otz, u8 *src, const Section *s, u32 *xy,
                 int buf) {
    unsigned char *p;
    if ((u32)otz >= 0x3F0) {
        return;
    }
    p = ArenaAlloc(buf, HOST_HEAD + s->size);
    if (p == NULL) {
        return;
    }
    memcpy(p + HOST_HEAD + 4, src + 4, s->size - 4);
    memcpy(p + HOST_HEAD + s->xy[0], &xy[0], 4);
    memcpy(p + HOST_HEAD + s->xy[1], &xy[1], 4);
    memcpy(p + HOST_HEAD + s->xy[2], &xy[2], 4);
    if (s->quad) {
        memcpy(p + HOST_HEAD + s->xy[3], &xy[3], 4);
    }
    setlen(p, (s->size - 4) / 4);
    addPrim(&ot[otz], p);
}

/* One section in the layout of a given model. */
typedef struct {
    u32 header;
    u32 size;
    u32 stride;
    u32 verts;
    u32 head; /* added to the PS1 offsets of the primitive's fields */
} Layout;

static const u32 host_size[8] = {
    sizeof(POLY_FT3), sizeof(POLY_FT4), sizeof(POLY_GT3), sizeof(POLY_GT4),
    sizeof(POLY_F3),  sizeof(POLY_F4),  sizeof(POLY_G3),  sizeof(POLY_G4),
};

static void HostLayout(Layout *l, int i) {
    const Section *s = &sections[i];
    u32 nverts = s->quad ? 4 : 3;
    u32 tail = s->stride - s->verts - nverts * 8;
    l->header = sizeof(PrimHeader);
    l->size = host_size[i];
    l->verts = 2 * l->size + (s->verts - 2 * s->size);
    l->stride = (l->verts + nverts * 8 + tail + 7) & ~7u;
    l->head = HOST_HEAD;
}

_Static_assert(sizeof(PrimHeader) == 8, "section header");
_Static_assert(offsetof(CellPrim, v) == 2 * sizeof(POLY_FT4), "cell verts");
_Static_assert(offsetof(BarPrim, v) == 2 * sizeof(POLY_F4) + 4, "bar verts");
_Static_assert(offsetof(FacePrim, v) == 2 * sizeof(POLY_G4) + 4, "face verts");

static int IsRaw(const void *p) {
    const u8 *b = p;
    return (b >= port_ram_mem && b < port_ram_mem + sizeof(port_ram_mem)) ||
           (b >= port_hw_mem && b < port_hw_mem + sizeof(port_hw_mem));
}

void func_80050BD0(void *model, OT_TYPE *ot, s32 idx) {
    u8 *a = model;
    int buf = idx != 0;
    int raw = IsRaw(model);
    int i;

    for (i = 0; i < 8; i++) {
        const Section *s = &sections[i];
        Layout l;
        u16 count;
        if (*(u16 *)(a + 2) != s->id) {
            continue;
        }
        if (raw) {
            l.header = 4;
            l.size = s->size;
            l.stride = s->stride;
            l.verts = s->verts;
            l.head = 0;
        } else {
            HostLayout(&l, i);
        }
        count = *(u16 *)a;
        a += l.header;
        for (; count != 0; count--, a += l.stride) {
            u8 *v = a + l.verts;
            u8 *prim = a + (buf ? l.size : 0);
            u32 xy[4];
            s32 flag;
            s32 opz;
            s32 otz;
            int k;

            gte_ldv3((SVECTOR *)v, (SVECTOR *)(v + 8), (SVECTOR *)(v + 16));
            gte_rtpt();
            gte_stflg(&flag);
            gte_nclip();
            gte_stopz(&opz);
            if (opz <= 0 || (flag & 0x60000)) {
                continue;
            }
            gte_stsxy3(&xy[0], &xy[1], &xy[2]);
            if (s->quad) {
                gte_ldv0((SVECTOR *)(v + 24));
                gte_rtps();
                gte_stsxy2(&xy[3]);
                gte_avsz4();
            } else {
                gte_avsz3();
            }
            gte_stotz(&otz);
            for (k = 0; k < 3 + s->quad; k++) {
                memcpy(prim + l.head + s->xy[k], &xy[k], 4);
            }
            if (raw) {
                Link(ot, otz >> 1, prim, s, xy, buf);
            } else if ((u32)(otz >> 1) < 0x3F0) {
                addPrim(&ot[otz >> 1], prim);
            }
        }
    }
}

typedef struct {
    size_t used[2];
    unsigned char data[2 * ARENA_SIZE];
} PortModelState;

size_t PortModelMaxStateSize(void) { return sizeof(PortModelState); }

size_t PortModelSaveState(void* dst) {
    PortModelState* s = (PortModelState*)dst;
    s->used[0] = arena_used[0];
    s->used[1] = arena_used[1];
    if (arena_used[0] > 0) {
        memcpy(s->data, arena[0], arena_used[0]);
    }
    if (arena_used[1] > 0) {
        memcpy(s->data + arena_used[0], arena[1], arena_used[1]);
    }
    return sizeof(s->used) + arena_used[0] + arena_used[1];
}

void PortModelLoadState(const void* src) {
    const PortModelState* s = (const PortModelState*)src;
    arena_used[0] = s->used[0];
    arena_used[1] = s->used[1];
    if (arena_used[0] > 0) {
        memcpy(arena[0], s->data, arena_used[0]);
    }
    if (arena_used[1] > 0) {
        memcpy(arena[1], s->data + arena_used[0], arena_used[1]);
    }
}
