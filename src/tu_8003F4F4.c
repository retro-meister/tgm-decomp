#include "game.h"

void func_80059098(s32 mode);
char *func_80055F5C(char *dst, char *src);
typedef struct {
    char name[0x18];
    u32 offset;
    s32 size;
} RomEntry;
typedef struct {
    s32 bank;
    u32 *ptr;
    s32 size;
    s32 saved0;
    s32 saved2;
    s32 saved3;
} RomReader;
void func_8006D70C(s32 arg0, s32 arg1);
s32 func_8006D7B0(s32 arg0);
extern RomReader D_8013C768;
extern RomEntry D_80172820[0x200];
typedef struct {
    s32 bank;
    u16 *ptr;
} RomReader_2;
typedef struct {
    s32 bank;
    u32 *ptr;
    s32 size;
} RomReader_3;
void func_8005BCBC(u32 *);
void func_8005BCCC(TIM_IMAGE *tim);
typedef struct {
    s32 w[8];
} Block32;
s32 func_80055CEC(char *name, s32 mode);
s32 func_80055CFC(s32 fd, void *buf, s32 size);
s32 func_80055D0C(s32 fd);
typedef struct {
    s16 state;
    u8 pad_02[6];
    s32 *dst;
    u8 pad_0C[4];
    char *filename;
    s32 fd;
} FileLoader;
void func_8004AD28(s32 x, s32 y, char *str, s32 color);
s32 func_8006369C(char *name, s32 mode, s32 arg2);
void func_800636BC(s32 fd);
s32 func_800636CC(s32 fd, void *buf, s32 size);
typedef struct {
    u8 pos[4];
    u32 size;
    char name[16];
} CdlFILE;
typedef struct {
    s16 state;
    u8 pad_02[6];
    void *dst;
    u8 pad_0C[4];
    char *filename;
    s32 fd;
    CdlFILE file;
} FileLoader_2;
s32 func_80069A50(u8 com, u8 *param, u8 *result);
CdlFILE *func_8006B794(CdlFILE *fp, char *name);
s32 func_8006C6B4(s32 sectors, void *buf, s32 mode);
s32 func_8006C7B4(s32 mode, u8 *result);
extern u8 D_8013C758;
typedef struct {
    char name[0x18];
    s32 offset;
    s32 size;
} RomEntry_2;
typedef struct {
    s16 state;
    u8 pad_02[6];
    void *dst;
    u8 pad_0C[4];
    char *filename;
    u8 pad_14[0x1C];
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
    s32 unk_40;
    s32 unk_44;
} FileLoader_3;
typedef struct {
    u8 pad_00[0x08];
    s32 *dst;
    u8 pad_0C[0x24];
    s32 bank;
    u16 *src;
    s32 remaining;
} RomReader_4;
extern SprtPair D_801857B8[2];
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
typedef struct {
    s16 unk_00;
    s16 unk_02;
    u32 unk_04;
    u32 unk_08;
    s16 unk_0C;
    char *unk_10;
} Unk8013C780;
extern Unk8013C780 D_8013C780;
extern u8 *D_80179768;
void func_8005018C(u8 *ot, void *prim);
extern u8 D_8013C7D0;

s32 func_8003F5AC(char *arg0);
s32 func_8003F7C8(u32 *dst);
void func_8003F8E8(void);
s32 func_8003FE08(void *arg0);
void func_80040184(s16 *state);
s32 func_800401FC(FileLoader_3 *arg0);
s32 func_80040304(RomReader_4 *r);
void func_800404B4(void);
u8 *func_800406D4(void);
void func_80040BBC(u32 *arg0);

char D_800741B4[] = { 0, 0, 0, 0 };

extern char *D_800741B8[10];
extern RECT D_800741E0[2];
extern s32 D_800741F0;
extern s32 D_800741F4;
extern s32 D_800741F8;

s32 func_8003F4F4(void *dst, char *name) {
    s32 ret;

    func_80059098(0);
    strcpy((char *)0x1F800000, D_800741B4);
    func_80055F5C((char *)0x1F800000, name);
    if (func_8003F5AC(name) == -1) {
        func_8003F8E8();
        return -1;
    }
    ret = func_8003F7C8(dst);
    func_8003F8E8();
    if (D_801C0068.unk_12 == 0) {
        ((void (*)(void *, char *))0x1FB80000)(dst, name);
    }
    return ret;
}

s32 func_8003F5AC(char *arg0) {
    s32 i;
    RomEntry *entry;

    D_8013C768.saved0 = func_8006D7B0(0);
    func_8006D70C(0, (D_8013C768.saved0 & ~0xF0) | 0x20);
    D_8013C768.saved2 = func_8006D7B0(2);
    func_8006D70C(2, (D_8013C768.saved2 & ~0x2FF) | 0x267);
    D_8013C768.saved3 = func_8006D7B0(3);
    func_8006D70C(3, (D_8013C768.saved3 & ~0x2FF) | 0x267);

    entry = D_80172820;
    for (i = 0; i < 0x200; entry++, i++) {
        if (entry->name[0] == 0) {
            break;
        }
        if (strcmp(entry->name, arg0) == 0) {
            D_8013C768.bank = (entry->offset - 0x1F400000) >> 22;
            if ((s32)entry->offset < 0x5FB80000) {
                D_8013C768.ptr = (u32 *)((entry->offset & 0x3FFFFF) + 0x1F400000);
            } else {
                D_8013C768.ptr = (u32 *)entry->offset;
            }
            D_8013C768.size = entry->size;
            *(u16 *)0x1FB00000 = D_8013C768.bank;
            return 0;
        }
    }
    return -1;
}

s32 func_8003F70C(u16 *dst, s32 size) {
    s32 n;

    while (size >= 0x400) {
        for (n = 0x400; n != 0; n -= 2) {
            *dst++ = *(*(RomReader_2 *)&D_8013C768).ptr++;
        }
        if ((u32)(*(RomReader_2 *)&D_8013C768).ptr > 0x1F7FFFFF) {
            (*(RomReader_2 *)&D_8013C768).bank++;
            (*(RomReader_2 *)&D_8013C768).ptr = (u16 *)0x1F400000;
            *(u16 *)0x1FB00000 = (*(RomReader_2 *)&D_8013C768).bank;
        }
        size -= 0x400;
    }
    for (; size > 0; size -= 2) {
        *dst++ = *(*(RomReader_2 *)&D_8013C768).ptr++;
    }
    return D_8013C770;
}

s32 func_8003F7C8(u32 *dst) {
    s32 n;

    n = (*(RomReader_3 *)&D_8013C768).size;
    if ((u32)(*(RomReader_3 *)&D_8013C768).ptr < 0x5FB80000) {
        if (((u32)(*(RomReader_3 *)&D_8013C768).ptr & 0xFFC00000) == (((u32)(*(RomReader_3 *)&D_8013C768).ptr + n) & 0xFFC00000)) {
            for (; n != 0; n -= 4) {
                *dst++ = *(*(RomReader_3 *)&D_8013C768).ptr++;
            }
        } else {
            for (; n != 0; n -= 4) {
                *dst++ = *(*(RomReader_3 *)&D_8013C768).ptr++;
                if ((u32)(*(RomReader_3 *)&D_8013C768).ptr > 0x1F7FFFFF) {
                    (*(RomReader_3 *)&D_8013C768).bank++;
                    *(u16 *)0x1FB00000 = (*(RomReader_3 *)&D_8013C768).bank;
                    (*(RomReader_3 *)&D_8013C768).ptr = (u32 *)0x1F400000;
                }
            }
        }
    } else {
        (*(RomReader_3 *)&D_8013C768).ptr = (u32 *)((u32)(*(RomReader_3 *)&D_8013C768).ptr - 0x40000000);
        for (; n != 0; n -= 4) {
            *dst++ = *(*(RomReader_3 *)&D_8013C768).ptr++;
        }
    }
    return D_8013C770;
}

void func_8003F8E8(void) {
}

void func_8003F8F0(u32 *addr, s32 id) {
    TIM_IMAGE tim;

    func_8005BCBC(addr);
    func_8005BCCC(&tim);
    func_80059098(0);
    switch (id) {
    case 1:
        tim.prect->x += 0x80;
        tim.crect->y += 2;
        break;
    case 2:
        tim.prect->x += 0x80;
        tim.crect->x += 0x80;
        break;
    case 8:
        tim.prect->x = 0;
        tim.prect->y = 0x200;
        tim.crect->x = 0x100;
        tim.crect->y = 0x200;
        break;
    case 16:
        tim.prect->x = 0x340;
        tim.prect->y = 0;
        tim.crect->x = 0x110;
        tim.crect->y = 0x1F0;
        break;
    case 17:
        tim.prect->x = 0x340;
        tim.prect->y = 0x80;
        tim.crect->x = 0x120;
        tim.crect->y = 0x1F0;
        break;
    case 32:
        tim.prect->y += 0x200;
        break;
    case 34:
        tim.prect->x += 0x40;
        tim.prect->y += 0x200;
        break;
    case 33:
        tim.prect->y += 0x200;
        tim.prect->x += 0x80;
        break;
    case 35:
        tim.prect->x += 0xC0;
        tim.prect->y += 0x200;
        break;
    case 48:
        tim.prect->y += 0x300;
        tim.crect->y += 0x200;
        break;
    }
    LoadImage(tim.prect, tim.paddr);
    if ((id < 0x20 || id == 0x30) && (tim.mode & 8)) {
        LoadImage(tim.crect, tim.caddr);
    }
    func_80059098(0);
}

void func_8003FB3C(u32 *data, s32 count, s16 x, s16 y) {
    RECT rect;
    s32 i;

    rect.x = x;
    rect.y = y;
    rect.w = 8;
    rect.h = 0x20;
    for (i = 0; i < count; i++) {
        LoadImage(&rect, data);
        rect.y += 0x20;
        if ((u8)rect.y == 0) {
            rect.y = y;
            rect.x += 8;
        }
        data += 0x80;
    }
}

void func_8003FBEC(u32 *data, s32 count, s16 x, s16 y) {
    RECT rect;
    s32 i;

    rect.x = x;
    rect.y = y;
    rect.w = 0x10;
    rect.h = 1;
    for (i = 0; i < count; i++) {
        LoadImage(&rect, data);
        rect.x += 0x10;
        if ((rect.x % 512) == 0) {
            rect.x = x;
            rect.y++;
        }
        data += 8;
    }
}

void func_8003FCA0(void) {
    Block32 *src = (Block32 *)0x1F3F8000;
    s32 i;

    for (i = 0; i < 0x200; i++) {
        ((Block32 *)&D_80172820)[i] = src[i];
    }
    if (D_801C0068.unk_12 == 0) {
        ((void (*)(s32, s32))0x1FB80000)(0, 0);
    }
}

void func_8003FD40(void) {
    if (*(u8 *)0x1FBFFFFE & 1) {
        D_801859A0 |= 1;
    } else {
        D_801859A0 &= ~1;
    }
}

void func_8003FD88(void) {
    D_801C0068.region = *(u8 *)0x1FBFFFFF;
}

s16 func_8003FD9C(s32 arg0, u16 arg1) {
    sprintf((char *)0x1F800000, "sim:ROMFILE/ATE%04X.ROM", arg1);
    sprintf((char *)0x1F800080, "sim:ROMFILE/ATE%04X.SUM", arg1);
    return func_8003FE08(arg0);
}

s32 func_8003FE08(void *arg0) {
    s32 fd;
    u32 i;
    s32 j;
    u16 *p16;
    u8 *p8;
    u16 sum16;
    u16 sum8;
    u16 *out;

    p16 = (u16 *)arg0;
    p8 = (u8 *)arg0;
    sum16 = 0;
    sum8 = 0;
    out = (u16 *)0x1F800100;
    fd = func_80055CEC((char *)0x1F800000, 0x200);
    if (fd == -1) {
        return 1;
    }
    func_80055CFC(fd, arg0, 0x80000);
    func_80055D0C(fd);
    for (i = 0; i < 0x40000; i++) {
        sum16 += *p16++;
    }
    for (j = 0; j < 0x80000; j++) {
        sum8 += *p8++;
    }
    fd = func_80055CEC((char *)0x1F800080, 0x200);
    if (fd == -1) {
        return 1;
    }
    sprintf((char *)0x1F800100, "WORD= %04XH\nBYTE= %04XH\n", sum16, sum8);
    func_80055CFC(fd, (void *)0x1F800100, 0x18);
    func_80055D0C(fd);
    out[0] = sum16;
    out[1] = sum8;
    return 0;
}

void func_8003FF4C(void) {
    func_80040184(func_800406D4());
}

void func_8003FF74(FileLoader *arg0) {
    s32 len;
    s32 *dst;
    s32 *src;

    switch (arg0->state) {
    case 1:
        if (arg0->fd != 0) {
            func_800636BC(arg0->fd);
            arg0->fd = 0;
        }
        strcpy((char *)0x1F800000, arg0->filename);
        arg0->fd = func_8006369C((char *)0x1F800000, 0, 0);
        if (arg0->fd == -1) {
            func_8004AD28(0x96, 0x1E, "OPEN ERROR", 2);
            return;
        }
        arg0->state = 2;
        return;
    case 2:
        if ((len = func_800636CC(arg0->fd, (void *)0x807F0000, 0x8000)) == 0) {
            func_800636BC(arg0->fd);
            arg0->fd = 0;
            arg0->state = 3;
            return;
        } else {
            s32 i;
            dst = arg0->dst;
            src = (s32 *)0x807F0000;
            for (i = len; i > 0; i -= 4) {
                *dst++ = *src++;
            }
            arg0->dst = dst;
            return;
        }
    }
}

void func_80040080(FileLoader_2 *arg0) {
    if (arg0->state == 0) {
        return;
    }
    switch (arg0->state) {
    case 0:
        break;
    case 1:
        strcpy((char *)0x1F800000, D_800741B4);
        func_80055F5C((char *)0x1F800000, arg0->filename);
        if (func_8006B794(&arg0->file, (char *)0x1F800000) != 0) {
            D_8013C758 = 0x80;
            func_80069A50(0xE, &D_8013C758, 0);
            func_80069A50(2, arg0->file.pos, 0);
            arg0->state = 2;
            break;
        }
        arg0->state = 3;
        break;
    case 2:
        func_8006C6B4((arg0->file.size + 0x7FF) >> 11, arg0->dst, D_8013C758);
        func_8006C7B4(0, 0);
        arg0->state = 3;
        break;
    case 3:
        arg0->state = 0;
        break;
    }
}

void func_80040184(s16 *state) {
    switch (*state) {
    case 0:
        break;
    case 1:
        if (func_800401FC(state)) {
            *state = 0;
        } else {
            *state = 2;
        }
        break;
    case 2:
        if (func_80040304(state) == 0) {
            *state = 3;
        }
        break;
    }
}

s32 func_800401FC(FileLoader_3 *arg0) {
    s32 i;
    RomEntry_2 *entry;

    arg0->unk_3C = func_8006D7B0(0);
    func_8006D70C(0, (arg0->unk_3C & ~0xF0) | 0x20);
    arg0->unk_40 = func_8006D7B0(2);
    func_8006D70C(2, (arg0->unk_40 & ~0x2FF) | 0x267);
    arg0->unk_44 = func_8006D7B0(3);
    func_8006D70C(3, (arg0->unk_44 & ~0x2FF) | 0x267);

    entry = ((RomEntry_2 *)&D_80172820);
    for (i = 0; i < 0x200; i++, entry++) {
        if (entry->name[0] == 0) {
            break;
        }
        if (strcmp(entry->name, arg0->filename) == 0) {
            arg0->unk_30 = 0;
            arg0->unk_34 = entry->offset;
            *(u16 *)0x1FB00000 = arg0->unk_30;
            arg0->unk_38 = entry->size;
            return 0;
        }
    }
    return -1;
}

s32 func_80040304(RomReader_4 *r) {
    s32 *dst = r->dst;
    s32 n = 0;

    do {
        if (r->remaining <= 0) {
            return 0;
        }
        n++;
        *dst++ = *r->src++;
        r->remaining -= 2;
        if ((u32)r->src > 0x1F7FFFFF) {
            r->bank++;
            *(u16 *)0x1FB00000 = r->bank;
            r->src = (u16 *)0x1F400000;
        }
    } while (n < 0x8000);
    r->dst = dst;
    return 1;
}

char *func_80040398(s32 arg0) {
    s32 i;

    if (arg0 >= 0) {
        if (arg0 < 10) {
            i = arg0;
        } else {
            i = 9;
        }
    } else {
        i = 0;
    }
    return D_800741B8[i];
}

s32 func_800403D0(s32 n) {
    s32 i;

    D_800741F0 = 0;
    D_800741F4 = 0;
    if (n != -1 && (n & 0x100)) {
        D_800741F4 = 1;
        n -= 0x100;
    }
    if (n < 0) {
        D_80172300.unk_0C = 0;
    } else {
        D_80172300.unk_0C = n;
    }
    if (n >= 10) {
        D_80172300.unk_0C = 9;
    }
    for (i = 0; i < 10; i++) {
        if (func_8003F4F4((void *)0x801C9000, D_800741B8[D_80172300.unk_0C]) >= 0) {
            break;
        }
    }
    func_80040BBC((u32 *)0x801C9000);
    func_800404B4();
    return 1;
}

void func_800404B4(void) {
    s16 i;
    s16 j;
    s16 x;
    SprtPair *p;
    SPRT *s;

    for (i = 0; i < 2; i++) {
        p = &D_801857B8[i];
        for (j = 0; j < 2; j++) {
            x = D_800741E0[j].x + D_800741F0 * 0xC0;
            func_80058A40(&p->tpage[j], 1, 0, func_8005863C(1, 1, j != 0 ? x - 0x80 : x, D_800741E0[j].y) & 0xFFFF);
            s = &p->sprt[j];
            func_80058934(s);
            s->clut = (D_800741F0 + 0x1E2) << 6;
            s->x0 = D_800741E0[j].x - 0x140;
            s->y0 = 0;
            if (D_800741F4 != 0) {
                s->r0 = 0x60;
                s->g0 = 0x60;
                s->b0 = 0x60;
            } else {
                s->r0 = 0x80;
                s->g0 = 0x80;
                s->b0 = 0x80;
            }
            (&p->sprt[j])->u0 = 0;
            (&p->sprt[j])->v0 = 0;
            (&p->sprt[j])->w = D_800741E0[j].w;
            (&p->sprt[j])->h = D_800741E0[j].h;
        }
    }
}

void func_80040678(s16 a, s16 b) {
    char buf[64];
    D_8013C780.unk_00 = a;
    D_8013C780.unk_0C = b;
    D_8013C780.unk_04 = 0x801C9000;
    D_8013C780.unk_08 = 0x801C9000;
    D_8013C780.unk_02 = (*(u16 *)&D_800741F0) ^ 1;
    D_8013C780.unk_10 = D_800741B8[b];
}

u8 *func_800406D4(void) {
    return ((u8 *)&D_8013C780);
}

void func_800406E0(void) {
    s32 i;
    SprtPair *p = &D_801857B8[D_80179770];

    for (i = 0; i < 2; i++) {
        func_8005018C(D_80179768 + 0x270, &p->sprt[i]);
        func_8005018C(D_80179768 + 0x270, &p->tpage[i]);
    }
}

static inline s32 clamp8(s32 x) {
    s32 v;

    if (x >= 0) {
        v = 0xFF;
        if (x < 0x100) {
            v = x;
        }
    } else {
        v = 0;
    }
    return v;
}

static inline s32 load_font(s32 n) {
    s32 i;

    D_800741F0 = 0;
    D_800741F4 = 0;
    if (n != -1 && (n & 0x100)) {
        D_800741F4 = 1;
        n -= 0x100;
    }
    if (n < 0) {
        D_80172300.unk_0C = 0;
    } else {
        D_80172300.unk_0C = n;
    }
    if (n >= 10) {
        D_80172300.unk_0C = 9;
    }
    for (i = 0; i < 10; i++) {
        if (func_8003F4F4((void *)0x801C9000, D_800741B8[D_80172300.unk_0C]) >= 0) {
            break;
        }
    }
    func_80040BBC((u32 *)0x801C9000);
    func_800404B4();
    return 1;
}

s32 func_80040788(void) {
    s32 i;
    s32 j;
    s32 r;
    s32 g;
    s32 b;
    SPRT *s;
    SprtPair *p;
    u8 *state = &D_8013C7D0;

    if (!(D_801C1208 & 8)) {
        D_800741F8 = 0;
        return 0;
    }
    if (D_800741F8 == 0) {
        *state = 0;
        D_800741F8 = 1;
    }
    p = &D_801857B8[D_80179770];
    switch (*state) {
    case 0:
        for (i = 0; i < 2; i++) {
            s = &p->sprt[i];
            r = s->r0;
            g = s->g0;
            b = s->b0;
            r += 0x10;
            g += 0x10;
            b += 0x10;
            r = clamp8(r);
            g = clamp8(g);
            b = clamp8(b);
            s->r0 = r;
            s->g0 = g;
            s->b0 = b;
        }
        if (r >= 0xFF && g >= 0xFF && b >= 0xFF) {
            (*state)++;
        }
        break;
    case 1:
        for (i = 0; i < 2; i++) {
            s = &p->sprt[i];
            r = s->r0;
            g = s->g0;
            b = s->b0;
            r -= 0x20;
            g -= 0x20;
            b -= 0x20;
            r = clamp8(r);
            g = clamp8(g);
            b = clamp8(b);
            s->r0 = r;
            s->g0 = g;
            s->b0 = b;
        }
        if (r <= 0 && g <= 0 && b <= 0) {
            (*state)++;
            load_font(-1);
            for (j = 0; j < 2; j++) {
                p = &D_801857B8[j];
                for (i = 0; i < 2; i++) {
                    p->sprt[i].r0 = 0;
                    p->sprt[i].g0 = 0;
                    p->sprt[i].b0 = 0;
                }
            }
        }
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            s = &p->sprt[i];
            r = s->r0;
            g = s->g0;
            b = s->b0;
            r += 0x20;
            g += 0x20;
            b += 0x20;
            r = clamp8(r);
            g = clamp8(g);
            b = clamp8(b);
            s->r0 = r;
            s->g0 = g;
            s->b0 = b;
        }
        if (r >= 0x80 && g >= 0x80 && b >= 0x80) {
            (*state)++;
        }
        break;
    case 3:
        for (j = 0; j < 2; j++) {
            p = &D_801857B8[j];
            for (i = 0; i < 2; i++) {
                p->sprt[i].r0 = 0x80;
                p->sprt[i].g0 = 0x80;
                p->sprt[i].b0 = 0x80;
            }
        }
        (*state)++;
        break;
    }
    return D_800741F8;
}

void func_80040BBC(u32 *arg0) {
    TIM_IMAGE tim;

    func_8005BCBC(arg0);
    func_8005BCCC(&tim);
    tim.prect->x = (*(RECT *)&D_800741E0).x + D_800741F0 * 0xC0;
    tim.prect->y = (*(RECT *)&D_800741E0).y;
    LoadImage(tim.prect, tim.paddr);
    tim.crect->x = 0;
    tim.crect->y = D_800741F0 + 0x1E2;
    LoadImage(tim.crect, tim.caddr);
    func_80059098(0);
}

char *D_800741B8[10] = {
    "TIM/TBG00.TIM", "TIM/TBG01.TIM", "TIM/TBG02.TIM", "TIM/TBG03.TIM", "TIM/TBG04.TIM",
    "TIM/TBG05.TIM", "TIM/TBG06.TIM", "TIM/TBG07.TIM", "TIM/TBG08.TIM", "TIM/TBG09.TIM",
};

RECT D_800741E0[2] = { { 320, 256, 256, 240 }, { 576, 256, 64, 240 } };

s32 D_800741F0 = 0;

s32 D_800741F4 = 0;

s32 D_800741F8 = 0;
