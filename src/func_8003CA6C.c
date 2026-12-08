#include "game.h"

#define setRGB0(p, _r0, _g0, _b0) \
    (p)->r0 = _r0, (p)->g0 = _g0, (p)->b0 = _b0

#define setUV4(p, _u0, _v0, _u1, _v1, _u2, _v2, _u3, _v3) \
    (p)->u0 = (_u0), (p)->v0 = (_v0), (p)->u1 = (_u1), (p)->v1 = (_v1), \
    (p)->u2 = (_u2), (p)->v2 = (_v2), (p)->u3 = (_u3), (p)->v3 = (_v3)

typedef struct {
    u32 unk00;
    POLY_FT4 ring[2];
    POLY_FT4 disc[2];
    DR_TPAGE tpage[2];
    s16 cx;
    s16 cy;
} RingPrims;

typedef struct {
    u8 pad00[4];
    u8 state;
    u8 inner;
    u8 outer;
    u8 pad07;
    s16 timer;
    u8 pad0A[2];
    s16 angA;
    s16 angB;
    u8 pad10[0xA8];
    RingPrims prims;
} RingEffect;

extern u8 *D_80179768;
extern s32 D_80179770;

void func_8005018C(void *ot, void *prim);
s32 func_8005FA5C(s32 a);
s32 func_8005FB2C(s32 a);

void func_8003CA6C(RingEffect *e) {
    RingPrims *p;
    s32 tick;
    s32 ang;
    s16 r;
    s16 cx;
    s16 cy;
    s16 c;

    p = &e->prims;
    tick = D_801C1208 & 2;
    tick = !tick;
    p->ring[D_80179770].tpage = 0x25;
    p->ring[D_80179770].clut = 0x2B94;
    setUV4(&p->ring[D_80179770], 0, 0x82, 0x2B, 0x82, 0, 0xAD, 0x2B, 0xAD);
    p->disc[D_80179770].tpage = 0x25;
    p->disc[D_80179770].clut = 0x2B94;
    setUV4(&p->disc[D_80179770], 0, 0x82, 0x2B, 0x82, 0, 0xAD, 0x2B, 0xAD);

    ang = e->angB;
    r = e->outer;
    cx = p->cx;
    cy = p->cy;
    c = 0x84 - r;
    setRGB0(&p->disc[D_80179770], c, c, c);
    p->disc[D_80179770].x0 = cx + (((r >> 1) * func_8005FA5C(ang)) >> 12);
    p->disc[D_80179770].y0 = cy + (((r >> 1) * func_8005FB2C(ang)) >> 12);
    ang -= 0x400;
    p->disc[D_80179770].x1 = cx + (((r >> 1) * func_8005FA5C(ang)) >> 12);
    p->disc[D_80179770].y1 = cy + (((r >> 1) * func_8005FB2C(ang)) >> 12);
    ang -= 0x400;
    p->disc[D_80179770].x3 = cx + (((r >> 1) * func_8005FA5C(ang)) >> 12);
    p->disc[D_80179770].y3 = cy + (((r >> 1) * func_8005FB2C(ang)) >> 12);
    ang -= 0x400;
    p->disc[D_80179770].x2 = cx + (((r >> 1) * func_8005FA5C(ang)) >> 12);
    p->disc[D_80179770].y2 = cy + (((r >> 1) * func_8005FB2C(ang)) >> 12);

    ang = e->angA;
    r = e->inner;
    p->ring[D_80179770].x0 = cx + (((r / 2) * func_8005FA5C(ang)) >> 12);
    p->ring[D_80179770].y0 = cy + (((r / 2) * func_8005FB2C(ang)) >> 12);
    ang -= 0x400;
    p->ring[D_80179770].x1 = cx + (((r / 2) * func_8005FA5C(ang)) >> 12);
    p->ring[D_80179770].y1 = cy + (((r / 2) * func_8005FB2C(ang)) >> 12);
    ang -= 0x400;
    p->ring[D_80179770].x3 = cx + (((r / 2) * func_8005FA5C(ang)) >> 12);
    p->ring[D_80179770].y3 = cy + (((r / 2) * func_8005FB2C(ang)) >> 12);
    ang -= 0x400;
    p->ring[D_80179770].x2 = cx + (((r / 2) * func_8005FA5C(ang)) >> 12);
    p->ring[D_80179770].y2 = cy + (((r / 2) * func_8005FB2C(ang)) >> 12);

    func_8005018C(D_80179768 + 0x84, &p->disc[D_80179770]);
    func_8005018C(D_80179768 + 0x84, &p->tpage[D_80179770]);

    if (tick) {
        e->angA = (e->angA - 0x28) & 0xFFF;
        e->angB = (e->angB - 0x38) & 0xFFF;
        e->outer += 2;
        if (--e->timer == 0) {
            e->state++;
        }
    }
    if (e->outer == 0x84) {
        e->state++;
    }
}
