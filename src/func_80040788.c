#include "game.h"

extern s32 D_800741F0;
extern s32 D_800741F8;
extern u8 D_8013C7D0;
extern char *D_800741B8[];
extern SprtPair D_801857B8[2];

void func_80040BBC(void *addr);
void func_800404B4(void);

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
    func_80040BBC((void *)0x801C9000);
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
