#include "game.h"

typedef struct Unk594 {
    u8 pad_00[0x13];
    u8 unk_13;
    u8 unk_14;
} Unk594;

typedef struct {
    u8 active;
    u8 arg;
    u8 pad_02[0x40A];
    PlayerState *owner;
} Channel;

typedef struct {
    POLY_FT4 poly[2][2];
    POLY_FT4 poly2[2][2];
} IntroWork;

#define setRGB0(p, _r0, _g0, _b0) ((p)->r0 = _r0, (p)->g0 = _g0, (p)->b0 = _b0)
#define setXY4(p, _x0, _y0, _x1, _y1, _x2, _y2, _x3, _y3) ((p)->x0 = _x0, (p)->y0 = _y0, (p)->x1 = _x1, (p)->y1 = _y1, (p)->x2 = _x2, (p)->y2 = _y2, (p)->x3 = _x3, (p)->y3 = _y3)
#define setXYWH(p, _x0, _y0, _w, _h) ((p)->x0 = (p)->x2 = (_x0), (p)->y0 = (p)->y1 = (_y0), (p)->x1 = (p)->x3 = (_x0) + (_w), (p)->y2 = (p)->y3 = (_y0) + (_h))
#define setUVWH(p, _u0, _v0, _w, _h) ((p)->u0 = (p)->u2 = (_u0), (p)->v0 = (p)->v1 = (_v0), (p)->u1 = (p)->u3 = (_u0) + (_w), (p)->v2 = (p)->v3 = (_v0) + (_h))
#define setUV4(p, _u0, _v0, _u1, _v1, _u2, _v2, _u3, _v3) ((p)->u0 = _u0, (p)->v0 = _v0, (p)->u1 = _u1, (p)->v1 = _v1, (p)->u2 = _u2, (p)->v2 = _v2, (p)->u3 = _u3, (p)->v3 = _v3)

extern u8 *D_80179768;
extern u16 D_8017976C;
extern s32 D_80179778;
extern s32 D_801C42A8;
extern u8 D_8012B030[];
extern s16 D_80124950[22][12];
extern POLY_FT4 D_8012AF70[2][2];
extern u8 D_800721DE[];
extern u8 D_80200000[];
extern s16 D_80073CD6;
extern s32 D_80072C84[];
extern u32 D_801859A0;
extern u8 D_80176930;
extern s32 D_80172328[6][2];

s32 func_80018F7C(PlayerState *p, s16 x, s16 y, s16 rot);
s32 func_8001910C(PlayerState *p, s16 x, s16 y, s16 rot);
void func_80019470(PlayerState *p);
s32 func_8001965C(PlayerState *p, s32 pad);
void func_80019740(PlayerState *p);
s32 func_8001A040(PlayerState *p);
void func_8001A320(PlayerState *p);
s32 func_8001A374(PlayerState *p);
void func_8001A3E0(PlayerState *p);
void func_8001A5A8(PlayerState *p);
void func_8001A664(PlayerState *p);
void func_8001A6E4(PlayerState *p, u8 col, u8 row, u32 lines);
void func_8001A834(PlayerState *p);
void func_8002EF7C(void);
void func_8002F078(void);
void func_8003EEA8(s16 arg0);
void func_80048ECC(u8 arg0);
Channel *func_8004ED18(void);
void func_8005018C(u8 *ot, void *prim);
u16 func_80051DCC(s32 arg0);
Unk594 *func_80051E80(s32 arg0);
u8 func_80051EB4(PlayerState *p);
s32 func_80051F98(Unk594 *s, PlayerState *p);
void func_80053228(PlayerState *p);
void func_80055EEC(void *dst, s32 c, s32 n);

void func_80011550(PlayerState *p) {
    IntroWork *w = (IntroWork *)0x801E4000;
    PlayerState *other;
    s32 i;
    s32 j;
    s32 n;
    s32 count;
    u16 piece;
    s32 speed;
    s32 steps;
    s32 y;
    s32 rot;
    u16 pad;
    u16 move;
    s32 saved;
    s32 key;
    u32 lines;
    u8 cleared;
    s32 bonus;
    s32 col;
    s32 row;
    s32 first;
    s32 hit;
    Object *obj;
    Channel *ch;
    POLY_FT4 *poly;
    u8 rank;

    if (p->unk_62 >= 100 && !(p->flags & 0x40000000)) {
        p->flags &= ~0x400000;
    } else {
        p->flags |= 0x400000;
    }
    if (p->flags & 0x100000) {
        func_80053228(p);
        if (!(D_801C1208 & 0x100)) {
            D_801C005C &= ~0x800;
        }
        func_8003EEA8(p->unk_34 + 6);
    }
    if (p->flags & 0x200000) {
        p->flags &= ~0x200000;
        p->unk_25 = 0x6E;
        p->flags = (p->flags & ~1) | 0x20000;
        if (!(D_801C1208 & 0x100)) {
            D_801C005C &= ~0x800;
        }
    }
    other = p->other;
    switch (p->unk_25) {
    case 0:
        if ((D_801C1208 & 8) || D_801C0068.unk_03 != 0) {
            p->unk_25 = 10;
            p->flags &= ~0x20000;
        } else {
            p->unk_25 = 0x5A;
            p->unk_28 = 0;
        }
        D_801C005C &= ~0x20;
        break;
    case 0x5A:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        func_800588D0(&w->poly[p->unk_34][D_80179770]);
        func_8005881C(&w->poly[p->unk_34][D_80179770], 1);
        setUV4(&w->poly[p->unk_34][D_80179770], 0, 0xD3, 0x64, 0xD3, 0, 0xE6, 0x64, 0xE6);
        w->poly[p->unk_34][D_80179770].tpage = func_80051DCC(2);
        w->poly[p->unk_34][D_80179770].clut = 0x7A48;
        setRGB0(&w->poly[p->unk_34][D_80179770], p->unk_28 * 5, p->unk_28 * 5, p->unk_28 * 5);
        if (D_801C1208 & 0x100) {
            if (p->unk_34 != 0) {
                setXY4(&w->poly[p->unk_34][D_80179770], 0xD3, 0x6E, 0x137, 0x6E, 0xD3, 0x81, 0x137, 0x81);
            } else {
                setXY4(&w->poly[p->unk_34][D_80179770], 6, 0x6E, 0x6A, 0x6E, 6, 0x81, 0x6A, 0x81);
            }
        } else {
            setXY4(&w->poly[p->unk_34][D_80179770], 0x6E, 0x6E, 0xD2, 0x6E, 0x6E, 0x81, 0xD2, 0x81);
        }
        func_8005018C(D_80179768 + 0x78, &w->poly[p->unk_34][D_80179770]);
        if (!(D_801C1208 & 3)) {
            p->unk_28++;
        }
        if (p->unk_28 >= 0x1A) {
            p->unk_28 = 0;
            p->unk_25++;
            func_8003F028(0, 0x20, -1);
            w->poly[p->unk_34][D_80179770 ^ 1].y0 = w->poly[p->unk_34][D_80179770].y0;
            w->poly[p->unk_34][D_80179770 ^ 1].y1 = w->poly[p->unk_34][D_80179770].y1;
            w->poly[p->unk_34][D_80179770 ^ 1].y2 = w->poly[p->unk_34][D_80179770].y2;
            w->poly[p->unk_34][D_80179770 ^ 1].y3 = w->poly[p->unk_34][D_80179770].y3;
            w->poly[p->unk_34][D_80179770 ^ 1].r0 = w->poly[p->unk_34][D_80179770].r0;
            w->poly[p->unk_34][D_80179770 ^ 1].g0 = w->poly[p->unk_34][D_80179770].g0;
            w->poly[p->unk_34][D_80179770 ^ 1].b0 = w->poly[p->unk_34][D_80179770].b0;
        }
        break;
    case 0x5B:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        func_8005881C(&w->poly[p->unk_34][D_80179770], 0);
        setRGB0(&w->poly[p->unk_34][D_80179770], 0x80, 0x80, 0x80);
        if (!(D_801C1208 & 3)) {
            p->unk_28++;
        }
        func_800588D0(&w->poly2[p->unk_34][D_80179770]);
        func_8005881C(&w->poly2[p->unk_34][D_80179770], 0);
        setUV4(&w->poly2[p->unk_34][D_80179770], 0, 0xD3, 0x64, 0xD3, 0, 0xE6, 0x64, 0xE6);
        setRGB0(&w->poly2[p->unk_34][D_80179770], 0x80, 0x80, 0x80);
        if (D_801C1208 & 0x100) {
            if (p->unk_34 != 0) {
                setXY4(&w->poly2[p->unk_34][D_80179770], 0xD3, 0x6E, 0x137, 0x6E, 0xD3, 0x81, 0x137, 0x81);
            } else {
                setXY4(&w->poly2[p->unk_34][D_80179770], 6, 0x6E, 0x6A, 0x6E, 6, 0x81, 0x6A, 0x81);
            }
        } else {
            setXY4(&w->poly2[p->unk_34][D_80179770], 0x6E, 0x6E, 0xD2, 0x6E, 0x6E, 0x81, 0xD2, 0x81);
        }
        w->poly2[p->unk_34][D_80179770].tpage = func_80051DCC(2);
        w->poly2[p->unk_34][D_80179770].clut = 0x7A48;
        func_8005018C(D_80179768 + 0x78, &w->poly2[p->unk_34][D_80179770]);
        if (p->unk_28 >= 0x1F) {
            p->unk_28 = 0;
            p->unk_25++;
        }
        break;
    case 0x5C:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        func_8005881C(&w->poly[p->unk_34][D_80179770], 1);
        setRGB0(&w->poly[p->unk_34][D_80179770], 0x96 - p->unk_28 * 6, 0x7D - p->unk_28 * 5, 0x7D - p->unk_28 * 5);
        if (D_801C1208 & 0x100) {
            if (p->unk_34 != 0) {
                setXY4(&w->poly[p->unk_34][D_80179770], 0xD3, 0x6E, 0x137, 0x6E, 0xD3, 0x81, 0x137, 0x81);
            } else {
                setXY4(&w->poly[p->unk_34][D_80179770], 6, 0x6E, 0x6A, 0x6E, 6, 0x81, 0x6A, 0x81);
            }
        } else {
            setXY4(&w->poly[p->unk_34][D_80179770], 0x6E, 0x6E, 0xD2, 0x6E, 0x6E, 0x81, 0xD2, 0x81);
        }
        func_8005018C(D_80179768 + 0x78, &w->poly[p->unk_34][D_80179770]);
        if (!(D_801C1208 & 3)) {
            p->unk_28++;
        }
        if (p->unk_28 >= 0x1A) {
            p->unk_28 = 0;
            p->unk_25++;
        }
        break;
    case 0x5D:
        p->unk_25++;
        break;
    case 0x5E:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        func_800588D0(&w->poly[p->unk_34][D_80179770]);
        func_8005881C(&w->poly[p->unk_34][D_80179770], 1);
        setUV4(&w->poly[p->unk_34][D_80179770], 0x70, 0xD3, 0x9E, 0xD3, 0x70, 0xE3, 0x9E, 0xE3);
        w->poly[p->unk_34][D_80179770].tpage = func_80051DCC(2);
        w->poly[p->unk_34][D_80179770].clut = 0x7A48;
        setRGB0(&w->poly[p->unk_34][D_80179770], p->unk_28 * 5, p->unk_28 * 5, p->unk_28 * 5);
        if (D_801C1208 & 0x100) {
            if (p->unk_34 != 0) {
                setXY4(&w->poly[p->unk_34][D_80179770], 0xEE, 0x70, 0x11C, 0x70, 0xEE, 0x80, 0x11C, 0x80);
            } else {
                setXY4(&w->poly[p->unk_34][D_80179770], 0x21, 0x70, 0x4F, 0x70, 0x21, 0x80, 0x4F, 0x80);
            }
        } else {
            setXY4(&w->poly[p->unk_34][D_80179770], 0x89, 0x70, 0xB7, 0x70, 0x89, 0x80, 0xB7, 0x80);
        }
        func_8005018C(D_80179768 + 0x78, &w->poly[p->unk_34][D_80179770]);
        if (!(D_801C1208 & 3)) {
            p->unk_28++;
        }
        if (p->unk_28 >= 0x1A) {
            p->unk_28 = 0;
            p->unk_25++;
            func_8003F028(0, 0x21, -1);
            w->poly[p->unk_34][D_80179770 ^ 1].y0 = w->poly[p->unk_34][D_80179770].y0;
            w->poly[p->unk_34][D_80179770 ^ 1].y1 = w->poly[p->unk_34][D_80179770].y1;
            w->poly[p->unk_34][D_80179770 ^ 1].y2 = w->poly[p->unk_34][D_80179770].y2;
            w->poly[p->unk_34][D_80179770 ^ 1].y3 = w->poly[p->unk_34][D_80179770].y3;
            w->poly[p->unk_34][D_80179770 ^ 1].r0 = w->poly[p->unk_34][D_80179770].r0;
            w->poly[p->unk_34][D_80179770 ^ 1].g0 = w->poly[p->unk_34][D_80179770].g0;
            w->poly[p->unk_34][D_80179770 ^ 1].b0 = w->poly[p->unk_34][D_80179770].b0;
        }
        break;
    case 0x5F:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        func_8005881C(&w->poly[p->unk_34][D_80179770], 0);
        setRGB0(&w->poly[p->unk_34][D_80179770], 0x80, 0x80, 0x80);
        if (!(D_801C1208 & 3)) {
            p->unk_28++;
        }
        func_8005018C(D_80179768 + 0x78, &w->poly[p->unk_34][D_80179770]);
        if (p->unk_28 >= 0x1F) {
            p->unk_28 = 0;
            p->unk_25++;
        }
        break;
    case 0x60:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        func_8005881C(&w->poly[p->unk_34][D_80179770], 1);
        setRGB0(&w->poly[p->unk_34][D_80179770], 0x7D - p->unk_28 * 5, 0x7D - p->unk_28 * 5, 0x7D - p->unk_28 * 5);
        if (D_801C1208 & 0x100) {
            if (p->unk_34 != 0) {
                setXY4(&w->poly[p->unk_34][D_80179770], 0xEE, 0x70, 0x11C, 0x70, 0xEE, 0x80, 0x11C, 0x80);
            } else {
                setXY4(&w->poly[p->unk_34][D_80179770], 0x21, 0x70, 0x4F, 0x70, 0x21, 0x80, 0x4F, 0x80);
            }
        } else {
            setXY4(&w->poly[p->unk_34][D_80179770], 0x89, 0x70, 0xB7, 0x70, 0x89, 0x80, 0xB7, 0x80);
        }
        func_8005018C(D_80179768 + 0x78, &w->poly[p->unk_34][D_80179770]);
        if (!(D_801C1208 & 3)) {
            p->unk_28++;
        }
        if (p->unk_28 >= 0x1A) {
            p->unk_25 = 10;
            p->flags &= ~0x20000;
        }
        break;
    case 0x64:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (!(D_801C1208 & 3) && !(p->flags & 8)) {
            if (p->flags & 0x4000000) {
                if (!(p->flags & 0x2000000)) {
                    p->flags &= ~0x4000000;
                    p->unk_25 = 10;
                }
            } else {
                p->unk_25 = 10;
            }
        }
        break;
    case 10:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (D_801C1208 & 3) {
            break;
        }
        if (p->flags & 8) {
            break;
        }
        p->flags &= ~0x2000;
        if (p->unk_AA != 0) {
            p->unk_25 = 0x46;
            if (p->flags & 0x8000000) {
                func_8003F028(0, 0x28, -1);
            }
            p->flags |= 0x20;
            break;
        }
        n = 3;
        p->unk_76++;
        p->unk_9C = p->unk_9A;
        do {
            piece = (u16)rng_step(&p->seed, 1) % 7;
            count = 0;
            for (i = 0; i < 4; i++) {
                if (p->history[i] == piece) {
                    count++;
                }
            }
            n--;
            if (count > 0) {
                piece = (u16)rng_step(&p->seed, 1) % 7;
            } else {
                n = 0;
            }
        } while (n != 0);
        for (i = 7; i > 0; i--) {
            p->history[i] = p->history[i - 1];
        }
        p->unk_9A = piece + 2;
        p->history[0] = piece;
        if ((p->flags & 0x1000000) || (D_801C1208 & 0x400000)) {
            p->unk_9C = (p->unk_9C & 0xFF0F) | 0x50;
        }
        if (D_801C1208 & 0x4000) {
            p->unk_9A = D_80200000[p->unk_76];
        }
        p->y.l = 0x15FFFF;
        p->x.l = 0x40000;
        p->unk_9E = 0;
        if (D_801C2128[p->unk_34] & 0x98) {
            if (D_801C2128[p->unk_34] & 0x88) {
                p->flags &= ~0x400;
                rot = (p->unk_9E + 1) % 4;
            } else {
                p->flags |= 0x400;
                rot = (p->unk_9E + 3) % 4;
            }
            if (func_80018F7C(p, p->x.w.hi, p->y.w.hi, rot) == 0) {
                func_8003F028(0, 4, -1);
                if (p->flags & 0x400) {
                    p->unk_9E = (p->unk_9E + 3) % 4;
                } else {
                    p->unk_9E = (p->unk_9E + 1) % 4;
                }
            }
        }
        p->flags &= ~0x200;
        speed = D_80072C84[p->unk_62];
        if (p->flags & 0x800000) {
            speed = 0x140000;
        }
        steps = speed >> 16;
        if (steps > 0) {
            y = p->y.l - (speed & 0xFFFF);
            if (func_80018F7C(p, p->x.w.hi, y >> 16, p->unk_9E) == 0) {
                do {
                    if (func_80018F7C(p, p->x.w.hi, (y >> 16) - 1, p->unk_9E) != 0) {
                        steps = 0;
                    } else {
                        y -= 0x10000;
                    }
                    steps--;
                } while (steps > 0);
            }
            p->y.l = y;
        }
        if ((D_801C1208 & 0x2008) == 8) {
            if ((u16)p->unk_38 >= 0x13) {
                func_8001A834(p);
            } else if (p->unk_AB == 0) {
                p->unk_38++;
            }
        }
        p->unk_3C = 0x1E;
        if (func_80018F7C(p, p->x.w.hi, p->y.w.hi, p->unk_9E) != 0) {
            p->unk_25 = 0x6E;
            p->flags &= ~1;
            break;
        }
        if (p->unk_9C & 0x100) {
            func_8003F028(0, 0x1F, -1);
        } else {
            func_8003F028(0, D_800721DE[p->unk_9A & 0xF], -1);
        }
        D_8012B030[p->unk_34] = 0;
        p->unk_25 = 0x14;
        break;
    case 0x14:
        pad = p->unk_34;
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (D_801C1208 & 3) {
            break;
        }
        if (p->flags & 0x2000) {
            p->flags &= ~0x2000;
            func_80019740(p);
            p->unk_25 = 0x64;
            break;
        }
        if (!(p->flags & 8)) {
            if ((D_801859A0 & 2) && (D_801C2120[p->unk_34] & 0x40)) {
                D_80176930++;
                if (D_80176930 >= 0x12) {
                    D_80176930 = 0;
                }
                p->unk_9A = (p->unk_9A | 0x100) & 0x7FF;
                p->unk_9A |= (D_80176930 + 1) << 11;
                if (D_801C2128[p->unk_34] & 0x20) {
                    p->flags |= 0x2000;
                    break;
                }
            }
            move = func_8001965C(p, pad);
            if (p->unk_3C != 0) {
                if ((D_801C2120[pad] & 0x80) || (D_801C2120[pad] & 8) || (p->flags & 0x100)) {
                    if (func_8001910C(p, p->x.w.hi, p->y.w.hi, (p->unk_9E + 1) % 4) == 0) {
                        if ((p->unk_9C & 0xF0) == 0x40) {
                            saved = p->unk_9C;
                            p->unk_9C &= 0xFFF0;
                            p->unk_9C |= p->unk_AC;
                            if (func_8001910C(p, p->x.w.hi, p->y.w.hi, p->unk_9E) != 0) {
                                p->unk_9C = saved;
                            }
                            if (func_8001910C(p, p->x.w.hi, p->y.w.hi, (p->unk_9E + 1) % 4) == 0) {
                                p->unk_9E = (p->unk_9E + 1) % 4;
                            }
                        } else {
                            p->unk_9E = (p->unk_9E + 1) % 4;
                        }
                    }
                }
                p->flags &= ~0x100;
                if (D_801C2120[pad] & 0x10) {
                    if (func_8001910C(p, p->x.w.hi, p->y.w.hi, (p->unk_9E + 3) % 4) == 0) {
                        if ((p->unk_9C & 0xF0) == 0x40) {
                            saved = p->unk_9C;
                            p->unk_9C &= 0xFFF0;
                            p->unk_9C |= p->unk_AC;
                            if (func_8001910C(p, p->x.w.hi, p->y.w.hi, p->unk_9E) != 0) {
                                p->unk_9C = saved;
                            }
                            if (func_8001910C(p, p->x.w.hi, p->y.w.hi, (p->unk_9E + 3) % 4) == 0) {
                                p->unk_9E = (p->unk_9E + 3) % 4;
                            }
                        } else {
                            p->unk_9E = (p->unk_9E + 3) % 4;
                        }
                    }
                }
                key = 0x2000;
                if (p->flags & 0x10000000) {
                    key = 0x8000;
                }
                if (move == key && func_80018F7C(p, p->x.w.hi + 1, p->y.w.hi, p->unk_9E) == 0) {
                    p->x.w.hi++;
                }
                key = 0x8000;
                if (p->flags & 0x10000000) {
                    key = 0x2000;
                }
                if (move == key && func_80018F7C(p, p->x.w.hi - 1, p->y.w.hi, p->unk_9E) == 0) {
                    p->x.w.hi--;
                }
            }
            speed = D_80072C84[p->unk_62];
            if ((D_801859A0 & 2) && (D_801C2128[0] & 0x40)) {
                speed = 0x400;
            }
            key = 0x4000;
            if (p->flags & 0x10000000) {
                key = 0x1000;
            }
            if ((D_801C2128[pad] & 0xF000) == key) {
                D_8012B030[p->unk_34]++;
                if (speed < 0x10000) {
                    speed = 0x10000;
                }
            }
            if (p->flags & 0x800000) {
                speed = 0x140000;
            }
            steps = speed >> 16;
            if (steps <= 0) {
                y = p->y.l - speed;
            } else {
                y = p->y.l - (speed & 0xFFFF);
                if (func_80018F7C(p, p->x.w.hi, y >> 16, p->unk_9E) == 0) {
                    do {
                        if (func_80018F7C(p, p->x.w.hi, (y >> 16) - 1, p->unk_9E) != 0) {
                            steps = 0;
                        } else {
                            y -= 0x10000;
                        }
                        steps--;
                    } while (steps > 0);
                }
            }
            row = y >> 16;
            if (func_80018F7C(p, p->x.w.hi, row, p->unk_9E) == 0) {
                if (row < p->y.w.hi) {
                    p->unk_3C = 0x1E;
                }
                p->y.l = y;
            }
            if (func_80018F7C(p, p->x.w.hi, p->y.w.hi - 1, p->unk_9E) != 0) {
                if (p->unk_3C == 0x1E) {
                    func_8003F028(0, 1, -1);
                }
                p->y.w.lo = 0xFFFF;
                p->unk_3C--;
                key = 0x4000;
                if (p->flags & 0x10000000) {
                    key = 0x1000;
                }
                if ((D_801C2128[pad] & 0xF000) == key) {
                    p->unk_3C = 0;
                }
            }
            if (p->unk_9C & 0x400) {
                p->unk_3C = 0;
            }
        }
        if (p->unk_3C <= 0) {
            if (p->unk_6C == 0) {
                p->unk_6C = 1;
            }
            p->unk_25 = 0x1E;
        }
        break;
    case 0x1E:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (p->unk_6C > 0) {
            break;
        }
        if (p->unk_6C == -1) {
            p->unk_6C = 0;
        }
        if (D_801C1208 & 8) {
            for (i = 1; i < 21; i++) {
                for (j = 1; j < 11; j++) {
                    D_80124950[i][j] = p->field[i][j];
                }
            }
        }
        func_80019470(p);
        if (D_801859A0 & 2) {
            if (D_801C2128[p->unk_34] & 2) {
                for (i = 1; i < 21; i++) {
                    for (j = 1; j < 11; j++) {
                        p->field[i][j] = 0;
                    }
                }
            }
        }
        lines = 0;
        cleared = 0;
        p->unk_98 = 0;
        p->flags &= ~0x40;
        for (i = 1; i < 21; i++) {
            hit = 0;
            for (j = 1; j < 11; j++) {
                if (p->field[i][j] == 0) {
                    hit = 1;
                }
            }
            if (hit == 0) {
                lines |= 1 << i;
                for (j = 1; j < 11; j++) {
                    if (other->unk_AA + cleared < 8 && (D_801C1208 & 8)) {
                        other->unk_2CC[other->unk_AA + cleared][j - 1] = D_80124950[i][j];
                    }
                    if (p->field[i][j] & 0x100) {
                        p->unk_98 = (u16)p->field[i][j] >> 11;
                        col = j;
                        row = i;
                    }
                }
                cleared++;
                p->flags |= 0x40;
            }
        }
        if (!(p->flags & 0x100000)) {
            if (cleared >= 4) {
                p->unk_50 += (cleared - 1) * 2;
                p->unk_62 += 4;
                p->unk_5A0++;
            } else if (cleared >= 3) {
                p->unk_50 += (cleared - 1) * 2;
                p->unk_62 += 3;
                p->unk_59C++;
                if (p->flags & 0x8000000) {
                    func_8003F028(0, 0x24, -1);
                }
            } else if (cleared >= 2) {
                p->unk_50 += (cleared - 1) * 2;
                p->unk_62 += 2;
                p->unk_598++;
                if (p->flags & 0x8000000) {
                    func_8003F028(0, 0x23, -1);
                }
            } else if (cleared == 1) {
                p->unk_62 += 1;
            } else {
                p->unk_50 = 1;
            }
            i = p->unk_62 >> 2;
            if (p->unk_62 & 3) {
                i++;
            }
            bonus = (i + D_8012B030[p->unk_34]) * cleared * p->unk_50;
        }
        p->unk_74 = (i + D_8012B030[p->unk_34]) * cleared;
        if (p->flags & 0x40000) {
            if (cleared == 0) {
                p->flags &= ~0x40000;
            } else {
                if (cleared >= 4) {
                    if (p->flags & 0x8000000) {
                        func_8003F028(0, 0x26, -1);
                    } else {
                        func_8003F028(0, 0xC, -1);
                    }
                } else {
                    func_8003F028(0, 9, -1);
                }
            }
        } else if (cleared >= 4) {
            if (p->flags & 0x8000000) {
                func_8003F028(0, 0x25, -1);
            } else {
                func_8003F028(0, 0xB, -1);
            }
            p->flags |= 0x40000;
        }
        if (other->unk_AA + cleared >= 9) {
            cleared = 8 - other->unk_AA;
        }
        if (p->unk_98 != 0) {
            func_8001A6E4(p, col, row, lines);
        }
        first = -1;
        for (i = 1; i < 21; i++) {
            hit = 0;
            if (lines & (1 << i)) {
                for (j = 1; j < 11; j++) {
                    if ((p->field[i][j] & 0xF0) == 0x30) {
                        lines = (lines | 0x80000000) & ~(1 << i);
                    }
                    if ((p->field[i][j] & 0xF0) == 0x20) {
                        lines = (lines | 0x80000000) & ~(1 << i);
                        p->field[i][j] &= 0xFF0F;
                        hit = 1;
                    } else {
                        obj = func_8004FDF4();
                        if (obj != NULL) {
                            obj->active = 1;
                            obj->type = 0;
                            obj->arg = 0;
                            obj->unk_08 = i;
                            obj->unk_0A = j;
                            if (first == -1) {
                                first = i;
                            }
                            if (p->flags & 0x20000000) {
                                obj->unk_0C = 1;
                            } else {
                                obj->unk_0C = p->field[i][j];
                            }
                            obj->owner = p;
                        }
                        p->field[i][j] = 0;
                    }
                }
                if (hit != 0) {
                    cleared--;
                }
            }
        }
        if ((!(D_801859A0 & 2) || !(D_801C2128[p->unk_34] & 2)) && !(p->flags & 0x100000)) {
            if (D_801C0068.unk_03 == 0) {
                if (func_8001A040(p) != 0) {
                    if (D_801C1208 & 8) {
                        if (cleared >= 2) {
                            for (i = 0; i < cleared; i++) {
                                for (j = 1; j < 11; j++) {
                                    D_80124950[i][j] = other->unk_2CC[other->unk_AA + i][j - 1];
                                }
                            }
                            for (i = 0; i < cleared; i++) {
                                for (j = 1; j < 11; j++) {
                                    if (other->unk_AA + i < 8) {
                                        other->unk_2CC[other->unk_AA + i][j - 1] = D_80124950[i][j];
                                    }
                                }
                            }
                            for (i = 0; i < cleared; i++) {
                                for (j = 1; j < 11; j++) {
                                    if (other->unk_AA + i + cleared < 8) {
                                        other->unk_2CC[other->unk_AA + i + cleared][j - 1] = D_80124950[i][j];
                                    }
                                }
                            }
                            cleared *= 2;
                            if (other->unk_AA + cleared >= 9) {
                                cleared = 8 - other->unk_AA;
                            }
                        }
                        obj = func_8004FDF4();
                        if (obj != NULL) {
                            obj->active = 1;
                            obj->type = 8;
                            obj->arg = 0;
                            obj->owner = p;
                        }
                    } else {
                        p->unk_35++;
                        p->score += bonus * 4;
                        obj = func_8004FDF4();
                        if (obj != NULL) {
                            obj->active = 1;
                            obj->type = 8;
                            obj->arg = 1;
                            obj->owner = p;
                        }
                    }
                } else {
                    p->score += bonus;
                }
            } else if (D_801C0068.unk_13 != 1 && D_801C0068.unk_13 != 3) {
                if (func_8001A040(p) != 0) {
                    p->unk_35++;
                    p->score += bonus * 4;
                    obj = func_8004FDF4();
                    if (obj != NULL) {
                        obj->active = 1;
                        obj->type = 8;
                        obj->arg = 1;
                        obj->owner = p;
                    }
                } else {
                    p->score += bonus;
                }
            }
        }
        if ((D_801C1208 & 8) && p->unk_98 == 0 && cleared >= 2) {
            other->unk_AA += cleared;
        }
        if (lines != 0) {
            p->unk_25 = 0x28;
            p->unk_28 = 0x28;
            p->unk_4C = lines;
            func_8003F028(0, 6, -1);
            p->flags |= 0x20;
            break;
        }
        p->unk_25 = 0x3C;
        p->unk_28 = 0x19;
        break;
    case 0x28:
        if (p->flags & 8) {
            break;
        }
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (!(D_801C1208 & 3)) {
            p->unk_28--;
            if (p->flags & 0x800) {
                p->flags &= ~0x800;
                p->unk_25 = 0x32;
            } else if (p->unk_28 == 0) {
                p->unk_25 = 0x32;
                p->unk_4C &= 0x7FFFFFFF;
            }
        }
        break;
    case 0x32:
        lines = p->unk_4C;
        p->unk_25 = 0x3C;
        p->unk_28 = 0x19;
        p->unk_2A = 0;
        p->unk_3A = 0;
        if (lines != 0) {
            i = 1;
            do {
                if (lines & (1 << i)) {
                    for (n = i; n < 21; n++) {
                        for (j = 1; j < 11; j++) {
                            p->field[n][j] = p->field[n + 1][j];
                        }
                    }
                    for (j = 1; j < 11; j++) {
                        p->field[21][j] = 0;
                    }
                    lines = (lines & ~(1 << i)) >> 1;
                    p->unk_60++;
                } else {
                    i++;
                }
            } while (lines != 0);
            func_8003F028(0, 3, -1);
            p->unk_4C = 0;
        }
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                if (p->field[i][j] & 0xF) {
                    break;
                }
            }
            if (j < 11) {
                break;
            }
        }
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if ((D_801C1208 & 8) && p->unk_98 != 0) {
            ch = func_8004ED18();
            if (ch != NULL) {
                ch->active = 1;
                ch->arg = p->unk_98;
                ch->owner = p;
            }
        }
        break;
    case 0x3C:
        if (!(p->flags & 8)) {
            if (p->flags & 0x10) {
                p->unk_24 = 2;
                break;
            }
            p->unk_28--;
            if (D_801C2128[p->unk_34] & 0xA000) {
                p->unk_3A++;
            } else {
                p->unk_3A = 0;
            }
        }
        if (p->unk_28 == 0) {
            p->unk_25 = 0x64;
            p->unk_2A = 0;
            p->flags &= ~0x20;
            if (!(p->flags & 0x100000)) {
                if (p->unk_62 < D_80073CD6) {
                    p->unk_62++;
                }
            }
            if ((D_801C1208 & 8) && p->unk_62 >= 200) {
                p->unk_62 = 199;
            }
            if (D_801C0068.unk_03 == 0) {
                func_8001A3E0(p);
            }
        }
        break;
    case 0x46:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (D_801C1208 & 3) {
            break;
        }
        for (i = 20; i >= 2; i--) {
            for (j = 1; j < 11; j++) {
                p->field[i][j] = p->field[i - 1][j];
            }
        }
        for (j = 1; j < 11; j++) {
            p->field[1][j] = p->unk_2CC[0][j - 1] & 0xF;
        }
        for (i = 0; i < 7; i++) {
            for (j = 0; j < 10; j++) {
                p->unk_2CC[i][j] = p->unk_2CC[i + 1][j];
            }
        }
        for (j = 9; j >= 0; j--) {
            p->unk_2CC[7][j] = 0;
        }
        p->unk_25 = 0x50;
        p->unk_28 = 4;
        p->unk_AA--;
        func_8003F028(0, 4, -1);
        break;
    case 0x50:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (D_801C1208 & 3) {
            break;
        }
        if (!(p->flags & 8)) {
            p->unk_28--;
            if (p->unk_AA == 0) {
                if (p->unk_28 == 0) {
                    p->unk_25 = 0x51;
                    p->unk_28 = 0xF;
                }
                break;
            }
        }
        if (p->unk_28 == 0) {
            p->unk_25 = 0x46;
        }
        break;
    case 0x51:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (!(D_801C1208 & 3) && !(p->flags & 8)) {
            p->unk_28--;
            if (p->unk_28 == 0) {
                p->flags &= ~0x20;
                if (p->unk_28 == 0) {
                    p->unk_25 = 0x64;
                }
            }
        }
        break;
    case 0x6E:
        p->unk_28 = 1;
        p->unk_25++;
        p->unk_2A = 4;
        if (!(D_801C1208 & 0x100)) {
            D_801C005C &= ~0x800;
        }
        func_8003EEA8(p->unk_34 + 6);
    case 0x6F:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (!(D_801C1208 & 3)) {
            if (!(D_801C1208 & 0x100)) {
                D_801C005C &= ~0x800;
            }
            j = 0;
            p->unk_25++;
            func_80019470(p);
            i = p->unk_28;
            for (; j < 11; j++) {
                if (p->field[i][j] != 0) {
                    p->field[i][j] = 1;
                }
            }
            p->unk_2A = 4;
        }
        break;
    case 0x70:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (!(D_801C1208 & 3)) {
            if (!(D_801C1208 & 0x100)) {
                D_801C005C &= ~0x800;
            }
            if (D_801C2128[p->unk_34] & 0x800) {
                p->unk_2A = 1;
            }
            if (--p->unk_2A == 0) {
                if (++p->unk_28 >= 0x16) {
                    p->unk_25++;
                    p->unk_28 = 400;
                    if (D_801C1208 & 8) {
                        p->unk_25 = 0x75;
                        D_801C005C |= 0x80;
                    }
                } else {
                    p->unk_25 = 0x6F;
                }
            }
        }
        break;
    case 0x71:
        if (!(p->flags & 0x100000)) {
            p->unk_25++;
            p->unk_594 = func_80051E80(p->unk_34);
            func_80055EEC(p->unk_594, 0, 0x1A);
            if (func_8001A374(p) != 0) {
                rank = func_80051EB4(p);
                p->unk_594->unk_14 = rank;
                if (rank != 0) {
                    p->unk_594->unk_13 = 1;
                }
            } else {
                p->unk_594->unk_13 = 0;
            }
            if (!(D_801C1208 & 0x100)) {
                D_801C005C &= ~0x800;
            }
        }
        break;
    case 0x72:
        if (!(D_801C1208 & 0x100)) {
            D_801C005C &= ~0x800;
        }
        if (p->unk_594->unk_13 != 0 && func_80051F98(p->unk_594, p) != 0) {
            break;
        }
        p->unk_25++;
    case 0x73:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (!(D_801C1208 & 3)) {
            if (!(D_801C1208 & 0x100)) {
                D_801C005C &= ~0x800;
                p->unk_28 = 1;
            } else {
                p->unk_28 = 1;
            }
            if (--p->unk_28 == 0) {
                p->unk_28 = 0xF0;
                i = p->unk_34;
                p->unk_25++;
                func_800588D0(&D_8012AF70[i][0]);
                func_8005881C(&D_8012AF70[i][0], 0);
                if (D_801C1208 & 0x100) {
                    j = 0xB;
                    if (p->unk_34 != 0) {
                        j = 0xD8;
                    }
                } else if (D_801C1208 & 8) {
                    j = 0xB;
                    if (p->unk_34 != 0) {
                        j = 0xD8;
                    }
                } else {
                    j = 0x72;
                }
                poly = &D_8012AF70[i][0];
                poly->y0 = 0x72;
                poly->y1 = 0x72;
                poly->y2 = 0x7E;
                poly->y3 = 0x7E;
                poly->x1 = j + 0x5D;
                poly->x3 = j + 0x5D;
                poly->v0 = 0x6E;
                poly->v1 = 0x6E;
                poly->v2 = 0x7A;
                poly->v3 = 0x7A;
                poly->x0 = j;
                poly->x2 = j;
                poly->u0 = 0x70;
                poly->u1 = 0xCD;
                poly->u2 = 0x70;
                poly->u3 = 0xCD;
                setRGB0(poly, 0x80, 0x80, 0x80);
                poly->tpage = func_80051DCC(0);
                poly->clut = 0x43E;
                D_8012AF70[i][1] = D_8012AF70[i][0];
                p->flags |= 0x80000;
                func_8001A5A8(p);
            }
        }
        break;
    case 0x74:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (D_801C1208 & 3) {
            break;
        }
        if (!(D_801C1208 & 0x100)) {
            D_801C005C &= ~0x800;
        }
        func_8001A664(p);
        if (D_801C2128[p->unk_34] & 0x800) {
            p->unk_28 = 1;
        }
        if (!(D_801C1208 & 8)) {
            if (--p->unk_28 == 0) {
                p->unk_24 = 1;
                p->unk_25 = 0;
                for (i = 0; i < 6; i++) {
                    D_80172328[i][p->unk_34] = 0;
                }
                p->unk_62 = 0;
                if (p->unk_34 == 0) {
                    key = 0x400;
                    D_801C005C &= ~0x200;
                } else {
                    key = 0x200;
                    D_801C005C &= ~0x400;
                }
                if (!(D_801C1208 & 0x100)) {
                    if (D_801C1208 & key) {
                        D_801C005C |= 0x800;
                    } else {
                        D_801C005C &= ~0x800;
                    }
                }
                D_801C005C |= 0x80;
                p->flags &= ~0x80000;
                if (p->flags & 0x8000) {
                    if (func_8001A374(p) != 0) {
                        D_80179778 += p->unk_54;
                        func_8002F078();
                    }
                } else if (func_8001A374(p) != 0) {
                    D_801C42A8 += p->unk_54;
                    func_8002EF7C();
                }
                func_8001A320(p);
                func_80048ECC(p->unk_34);
                break;
            }
        }
        if (D_8017976C & 2) {
            D_8012AF70[p->unk_34][D_80179770].clut = 0x43E;
        } else {
            D_8012AF70[p->unk_34][D_80179770].clut = 0x47E;
        }
        func_8005018C(D_80179768 + 0x80, &D_8012AF70[p->unk_34][D_80179770]);
        break;
    case 0x75:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
        }
        break;
    }
}
