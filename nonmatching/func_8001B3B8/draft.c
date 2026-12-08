#include "game.h"

#define setRGB0(p, _r0, _g0, _b0) \
    (p)->r0 = (_r0), (p)->g0 = (_g0), (p)->b0 = (_b0)
#define setXY4(p, _x0, _y0, _x1, _y1, _x2, _y2, _x3, _y3) \
    (p)->x0 = (_x0), (p)->y0 = (_y0), \
    (p)->x1 = (_x1), (p)->y1 = (_y1), \
    (p)->x2 = (_x2), (p)->y2 = (_y2), \
    (p)->x3 = (_x3), (p)->y3 = (_y3)
#define setXYWH(p, _x0, _y0, _w, _h) \
    (p)->x0 = (_x0), (p)->y0 = (_y0), \
    (p)->x1 = (_x0) + (_w), (p)->y1 = (_y0), \
    (p)->x2 = (_x0), (p)->y2 = (_y0) + (_h), \
    (p)->x3 = (_x0) + (_w), (p)->y3 = (_y0) + (_h)
#define setUV4(p, _u0, _v0, _u1, _v1, _u2, _v2, _u3, _v3) \
    (p)->u0 = (_u0), (p)->v0 = (_v0), \
    (p)->u1 = (_u1), (p)->v1 = (_v1), \
    (p)->u2 = (_u2), (p)->v2 = (_v2), \
    (p)->u3 = (_u3), (p)->v3 = (_v3)

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 state;
    u8 sub;
    s16 timer;
    s16 unk_06;
    u8 pad_08[0x02];
    s16 unk_0A;
    u8 unk_0C;
    u8 round;
    u8 wins[2];
    u8 unk_10;
    u8 unk_11;
    u8 pad_12[0x06];
    s32 unk_18[2];
    s16 unk_20;
    s16 unk_22;
} VsMatch;

typedef struct {
    POLY_FT4 ft4[5][2];
    DR_TPAGE tpage[2];
    POLY_F4 f4[2];
    s32 scale;
    u8 frame;
    u8 dir;
} VsPrims;

#define VS ((VsPrims *)0x801E6000)

extern VsMatch D_80172300;
extern u8 *D_80179768;
extern s32 D_80179770;
extern u16 D_8017976C;
extern u8 D_8017230D;
extern u8 D_80170370[];
extern char D_8006E01C[];
extern Object D_80185BE0[0x6A];

void func_80010630(PlayerState *p);
void func_800107CC(PlayerState *p);
void func_800155B4(void);
void func_8001E7E4(void);
void func_800396E4(void);
s32 func_80039728(u8 type, u8 arg, s16 timer);
void func_8003A74C(void *arg0);
void func_8003A8B0(void *arg0);
void func_8003EDF4(s16 arg0);
void func_8003EEA8(s16 arg0);
void func_8003EECC(void);
void func_800477A0(void);
void func_80048ECC(s32 arg0);
s32 func_800491AC(void);
s32 func_800491D0(void);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);
void func_8004EC7C(void);
void func_8004EDC8(void);
void func_8004FD6C(void);
void func_8004FEA0(void);
void func_8005018C(u8 *ot, void *prim);
u16 func_80051DCC(s32 arg0);
u16 func_80051E10(s32 arg0);
s32 func_80055F1C(void);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
s32 func_8005FE4C(s32 x);

void func_8001B3B8(void) {
    VsPrims *vs = VS;
    PlayerState *p1 = &D_80176938[0];
    PlayerState *p2 = &D_80176938[1];
    POLY_F4 *f;
    Object *obj;
    Object *task;
    s32 i;
    s32 val;
    s32 j;
    s32 x;
    RECT rect;

    switch (D_80172300.state) {
    case 0:
        D_80172300.sub = 0;
        D_80172300.round = 1;
        D_80172300.wins[1] = 0;
        D_80172300.wins[0] = 0;
        D_80172300.unk_22 = 0;
        D_80172300.unk_20 = 0;
        p1->unk_78[1] = 0;
        p2->unk_78[1] = 0;
        D_80172300.state++;
        D_801C005C &= ~0x2000;
        func_80048ECC(-1);
        func_8003EEA8(6);
        func_8003EEA8(7);
        if (D_801C1208 & 0x1000) {
            func_80010630(p1);
            D_80172300.unk_18[0] = -0x676000;
            D_80172300.unk_18[1] = 0;
        } else {
            func_80010630(p2);
            D_80172300.unk_18[0] = 0;
            D_80172300.unk_18[1] = 0x676000;
        }
        D_801C005C |= 0x8000;
        for (i = 0, val = 0x80; i < 5; i++) {
            func_800588D0(&vs->ft4[i][0]);
            func_8005881C(&vs->ft4[i][0], 0);
            setRGB0(&vs->ft4[i][0], val, val, val);
            vs->ft4[i][0].tpage = func_80051DCC(2);
            vs->ft4[i][0].clut = func_80051E10(0);
            vs->ft4[i][1] = vs->ft4[i][0];
        }
        f = &vs->f4[0];
        func_800588BC(f);
        func_8005881C(f, 1);
        setRGB0(&vs->f4[0], 0x50, 0x50, 0x50);
        setXY4(&vs->f4[0], 0, 0, 0x140, 0, 0, 0xF0, 0x140, 0xF0);
        vs->f4[1] = vs->f4[0];
        func_80058A40(&vs->tpage[0], 1, 0, 0x40);
        vs->tpage[1] = vs->tpage[0];
        vs->ft4[4][0].tpage = func_80051DCC(0);
        vs->ft4[4][0].clut = func_80051E10(0);
        setXY4(&vs->ft4[4][0], 0x27, 0x71, 0x119, 0x71, 0x27, 0x80, 0x119, 0x80);
        setUV4(&vs->ft4[4][0], 0, 0x5E, 0xF2, 0x5E, 0, 0x6D, 0xF2, 0x6D);
        setRGB0(&vs->ft4[4][0], 0x80, 0x80, 0x80);
        vs->ft4[4][1] = vs->ft4[4][0];
        vs->frame = 0;
        vs->dir = 0;
        D_801C0068.unk_06 = 1;
    case 1:
        switch (D_80172300.sub) {
        case 0:
            D_80172300.unk_06 = 0x500;
            D_80172300.sub = 1;
            D_80172300.timer = 50;
        case 1:
            if (D_801C1208 & 0x1000) {
                i = -0x62000;
                D_80172300.unk_18[0] += (i - D_80172300.unk_18[0]) >> 1;
            } else {
                i = 0x62000;
                D_80172300.unk_18[1] += (i - D_80172300.unk_18[1]) >> 1;
            }
            i = (D_80172300.unk_18[0] - D_80172300.unk_18[1]) >> 8;
            if (func_8005FE4C(i * i) < 0x700) {
                D_80172300.sub++;
                func_8003F028(0, 0x19, -1);
                task = func_8004FDF4();
                if (task != NULL) {
                    task->active = 1;
                    task->type = 3;
                }
                task = func_8004FDF4();
                if (task != NULL) {
                    task->active = 1;
                    task->type = 3;
                }
                task = func_8004FDF4();
                if (task != NULL) {
                    task->active = 1;
                    task->type = 3;
                }
                task = func_8004FDF4();
                if (task != NULL) {
                    task->active = 1;
                    task->type = 3;
                }
            }
            break;
        case 2:
            i = (-0xAF000 - D_80172300.unk_18[0]) >> 2;
            if (i >> 12) {
                D_80172300.unk_18[0] += i;
            } else {
                D_80172300.unk_18[0] = -0xAF000;
            }
            i = (0xAF000 - D_80172300.unk_18[1]) >> 2;
            if (i >> 12) {
                D_80172300.unk_18[1] += i;
            } else {
                D_80172300.unk_18[1] = 0xAF000;
            }
            vs->ft4[4][D_80179770].clut = ((vs->frame + 0x1E8) << 6) | 4;
            if (vs->dir) {
                if (vs->frame == 0) {
                    vs->dir = 0;
                } else {
                    vs->frame--;
                }
            } else {
                if (vs->frame == 14) {
                    vs->dir = 1;
                } else {
                    vs->frame++;
                }
            }
            func_8005018C(D_80179768 + 0x74, &vs->ft4[4][D_80179770]);
            if (--D_80172300.timer == 0) {
                D_80172300.timer = 60;
                D_80172300.sub++;
            }
            func_8004FEA0();
            break;
        case 3:
            i = (-0xAF000 - D_80172300.unk_18[0]) >> 1;
            if (i >> 12) {
                D_80172300.unk_18[0] += i;
            } else {
                D_80172300.unk_18[0] = -0xAF000;
            }
            i = (0xAF000 - D_80172300.unk_18[1]) >> 1;
            if (i >> 12) {
                D_80172300.unk_18[1] += i;
            } else {
                D_80172300.unk_18[1] = 0xAF000;
            }
            D_80172300.unk_06 += (0x400 - D_80172300.unk_06) >> 5;
            i = D_80172300.unk_06 >> 4;
            setRGB0(&vs->f4[D_80179770], i, i, i);
            if (D_801C1208 & 4) {
                vs->ft4[4][D_80179770].clut = ((vs->frame + 0x1E8) << 6) | 4;
                if (vs->dir) {
                    if (vs->frame == 0) {
                        vs->dir = 0;
                    } else {
                        vs->frame--;
                    }
                } else {
                    if (vs->frame == 14) {
                        vs->dir = 1;
                    } else {
                        vs->frame++;
                    }
                }
                func_8005018C(D_80179768 + 0x74, &vs->ft4[4][D_80179770]);
                if (--D_80172300.timer == 0) {
                    D_801C0068.unk_06 = 0;
                    D_80172300.state++;
                }
            }
            func_8004FEA0();
            break;
        }
        func_800155B4();
        func_8003A8B0(D_80170370);
        break;
    case 2:
        D_80172300.unk_18[0] = -0xAF000;
        D_80172300.unk_18[1] = 0xAF000;
        func_800155B4();
        if ((p1->flags & 0x80) && (p2->flags & 0x80)) {
            D_80172300.state++;
            func_80059000(1);
            func_8003A74C(D_80170370);
            func_8004EC7C();
            func_8004FD6C();
            func_800406E0();
            D_80172300.timer = 60;
            D_801C005C |= 8;
            D_801C005C &= ~0x8000;
            D_801C005C &= ~0x10;
            D_801C005C &= ~0x20000;
            D_80176938[0].unk_9A &= ~0x100;
            D_80176938[1].unk_9A &= ~0x100;
            if (func_800491AC() == D_80172300.round) {
                setUV4(&vs->ft4[0][0], 0, 0x37, 0x80, 0x37, 0, 0x56, 0x80, 0x56);
                setXY4(&vs->ft4[0][0], 9, 0x68, 0x89, 0x68, 9, 0x87, 0x89, 0x87);
                vs->ft4[0][1] = vs->ft4[0][0];
                setUV4(&vs->ft4[1][0], 0, 0x88, 0xA0, 0x88, 0, 0xA8, 0xA0, 0xA8);
                setXY4(&vs->ft4[1][0], 0x98, 0x68, 0x138, 0x68, 0x98, 0x88, 0x138, 0x88);
                vs->ft4[1][1] = vs->ft4[1][0];
            } else {
                setUV4(&vs->ft4[0][0], 0, 0x88, 0x9F, 0x88, 0, 0xA8, 0x9F, 0xA8);
                setXY4(&vs->ft4[0][0], 0x3E, 0x68, 0xDE, 0x68, 0x3E, 0x88, 0xDE, 0x88);
                vs->ft4[0][1] = vs->ft4[0][0];
                setUV4(&vs->ft4[1][0], (D_80172300.round - 1) * 22 + 0x7D, 0x67,
                       (D_80172300.round - 1) * 22 + 0x93, 0x67,
                       (D_80172300.round - 1) * 22 + 0x7D, 0x87,
                       (D_80172300.round - 1) * 22 + 0x93, 0x87);
                setXY4(&vs->ft4[1][0], 0xED, 0x69, 0x103, 0x69, 0xED, 0x89, 0x103, 0x89);
                vs->ft4[1][1] = vs->ft4[1][0];
            }
            if (!(D_801C1204 & 3)) {
                D_80172300.timer = 70;
                setUV4(&vs->ft4[0][0], 0, 0xAA, 0xB2, 0xAA, 0, 0xD1, 0xB2, 0xD1);
                setXY4(&vs->ft4[0][0], 0x1F, 0x64, 0xD1, 0x64, 0x1F, 0x8B, 0xD1, 0x8B);
                setRGB0(&vs->ft4[0][0], 0, 0, 0);
                D_80172300.state++;
                D_801C005C &= ~1;
                func_8005881C(&vs->ft4[0][0], 1);
                vs->ft4[0][1] = vs->ft4[0][0];
                vs->scale = 0x80000;
                func_8003F028(0, 0x20, -1);
            }
        } else {
            func_8003A8B0(D_80170370);
        }
        func_800107CC(p1);
        func_800107CC(p2);
        func_800477A0();
        break;
    case 3:
        i = vs->f4[D_80179770].r0;
        i += (0x40 - i) >> 2;
        setRGB0(&vs->f4[D_80179770], i, i, i);
        func_800155B4();
        func_8003A8B0(D_80170370);
        if (--D_80172300.timer == 0) {
            D_80172300.timer = 70;
            setUV4(&vs->ft4[0][0], 0, 0xAA, 0xB2, 0xAA, 0, 0xD1, 0xB2, 0xD1);
            setXY4(&vs->ft4[0][0], 0x1F, 0x64, 0xD1, 0x64, 0x1F, 0x8B, 0xD1, 0x8B);
            setRGB0(&vs->ft4[0][0], 0, 0, 0);
            D_80172300.state++;
            D_801C005C &= ~1;
            func_8005881C(&vs->ft4[0][0], 1);
            vs->ft4[0][1] = vs->ft4[0][0];
            vs->scale = 0x80000;
            func_8003F028(0, 0x20, -1);
            break;
        }
        func_8005018C(D_80179768 + 0x78, &vs->ft4[0][D_80179770]);
        func_8005018C(D_80179768 + 0x78, &vs->ft4[1][D_80179770]);
        func_800107CC(p1);
        func_800107CC(p2);
        break;
    case 4:
        if ((D_801C2128[0] & 0x800) && (D_801C2128[1] & 0x800) && D_8017230D == 1) {
            D_801C005C |= 0x2000;
        }
        if (D_801C1208 & 0x2000) {
            func_8004AD28(0x70, 0x96, D_8006E01C, 0xB);
        }
        i = (vs->scale * 0xB2) >> 16;
        j = (vs->scale * 0x27) >> 16;
        setXYWH(&vs->ft4[0][D_80179770], (0x140 - i) / 2, (0xF0 - j) / 2, i, j);
        if (vs->scale > 0x10000) {
            vs->scale -= 0x4000;
        }
        i = vs->ft4[0][D_80179770].r0;
        if (i < 0x80) {
            i += 8;
        }
        setRGB0(&vs->ft4[0][D_80179770], i, i, i);
        if (vs->scale == 0x10000) {
            func_8005881C(&vs->ft4[0][D_80179770], 0);
        }
        D_801C005C |= 1;
        func_800155B4();
        func_8003A8B0(D_80170370);
        if (--D_80172300.timer == 0) {
            D_80172300.timer = 30;
            setUV4(&vs->ft4[1][0], 0, 0x57, 0x7C, 0x57, 0, 0x86, 0x7C, 0x86);
            setXY4(&vs->ft4[1][0], 0x62, 0x60, 0xDE, 0x60, 0x62, 0x8F, 0xDE, 0x8F);
            D_80172300.state++;
            setRGB0(&vs->ft4[1][D_80179770], 0x84, 0x84, 0x84);
            func_8005881C(&vs->ft4[1][0], 0);
            vs->ft4[1][1] = vs->ft4[1][0];
            vs->scale = 0x10000;
            func_8003F028(0, 0x21, -1);
            func_8003EDF4(0x420);
        }
        func_8005018C(D_80179768 + 0x78, &vs->ft4[0][D_80179770]);
        func_800107CC(p1);
        func_800107CC(p2);
        break;
    case 5:
        if ((D_801C2128[0] & 0x800) && (D_801C2128[1] & 0x800) && D_8017230D == 1) {
            D_801C005C |= 0x2000;
        }
        if (D_801C1208 & 0x2000) {
            func_8004AD28(0x70, 0x96, D_8006E01C, 0xB);
        }
        i = (vs->scale * 0x7C) >> 16;
        j = (vs->scale * 0x2F) >> 16;
        setXYWH(&vs->ft4[1][D_80179770], (0x140 - i) / 2, (0xF0 - j) / 2, i, j);
        vs->scale += 0x4000;
        func_8005018C(D_80179768 + 0x78, &vs->ft4[1][D_80179770]);
        i = vs->ft4[1][D_80179770].r0;
        if (i >= 0x10) {
            i -= 0x10;
        }
        setRGB0(&vs->ft4[1][D_80179770], i, i, i);
        if (i < 0x80) {
            func_8005881C(&vs->ft4[1][D_80179770], 1);
        }
        func_800155B4();
        func_8003A8B0(D_80170370);
        if (--D_80172300.timer == 0) {
            D_80172300.state++;
            D_801C005C &= ~1;
            D_801C005C &= ~4;
            p1->flags &= ~8;
            p2->flags &= ~8;
        }
        if (D_80172300.timer < 20) {
            i = vs->f4[D_80179770].r0;
            i += -i >> 3;
            setRGB0(&vs->f4[D_80179770], i, i, i);
        }
        func_800107CC(p1);
        func_800107CC(p2);
        break;
    case 6:
        if (!(D_801C1208 & 3)) {
            PlayerState *a = &D_80176938[0];
            PlayerState *b = &D_80176938[1];
            if (a->flags & 1) {
                a->unk_54++;
            }
            if (b->flags & 1) {
                D_80176938[1].unk_54++;
            }
            if (a->unk_54 == 0x43F8) {
                func_8003F028(0, 8, 5);
            }
            if (a->unk_54 >= 0x4650) {
                a->flags &= ~1;
                b->flags &= ~1;
            }
        }
        func_800107CC(p1);
        func_800107CC(p2);
        func_8004EDC8();
        func_8004FEA0();
        func_800155B4();
        func_8003A8B0(D_80170370);
        if (!(p1->flags & 1) || !(p2->flags & 1)) {
            D_80172300.timer = 200;
            D_80172300.unk_0A = 0;
            D_80172300.sub = 0;
            D_80172300.state++;
            func_8003EECC();
            D_801C005C |= 0x20000;
            func_80048ECC(-1);
            p1->flags |= 8;
            p2->flags |= 8;
            if (!(p1->flags & 1) && !(p2->flags & 1)) {
                D_80172300.unk_06 = 0;
                D_80172300.wins[0]++;
                D_80172300.wins[1]++;
                func_8005881C(&vs->ft4[0][0], 0);
                setUV4(&vs->ft4[0][0], 0xA0, 0x4A, 0xD0, 0x4A, 0xA0, 0x55, 0xD0, 0x55);
                setRGB0(&vs->ft4[0][0], 0x80, 0x80, 0x80);
                vs->ft4[0][0].tpage = func_80051DCC(2);
                vs->ft4[0][0].clut = 0x43E;
                vs->ft4[0][1] = vs->ft4[0][0];
                func_8005881C(&vs->ft4[1][0], 0);
                setUV4(&vs->ft4[1][0], 0xA0, 0x4A, 0xD0, 0x4A, 0xA0, 0x55, 0xD0, 0x55);
                setRGB0(&vs->ft4[1][0], 0x80, 0x80, 0x80);
                vs->ft4[1][0].tpage = func_80051DCC(2);
                vs->ft4[0][0].clut = 0x43E;
                vs->ft4[1][1] = vs->ft4[1][0];
                break;
            }
            if (p1->flags & 1) {
                D_80172300.unk_06 = 1;
                D_80172300.wins[0]++;
            } else {
                D_80172300.unk_06 = 2;
                D_80172300.wins[1]++;
            }
            func_8005881C(&vs->ft4[0][0], 0);
            setRGB0(&vs->ft4[0][0], 0x80, 0x80, 0x80);
            setUV4(&vs->ft4[0][0], 0x50, 0x24, 0x76, 0x24, 0x50, 0x30, 0x76, 0x30);
            vs->ft4[0][0].tpage = func_80051DCC(2);
            vs->ft4[0][0].clut = 0x43E;
            vs->ft4[0][1] = vs->ft4[0][0];
            func_8005881C(&vs->ft4[1][0], 0);
            setRGB0(&vs->ft4[1][0], 0x80, 0x80, 0x80);
            setUV4(&vs->ft4[1][0], 0xA0, 0x24, 0xCD, 0x24, 0xA0, 0x30, 0xCD, 0x30);
            vs->ft4[1][0].tpage = func_80051DCC(2);
            vs->ft4[0][0].clut = 0x43E;
            vs->ft4[1][1] = vs->ft4[1][0];
        }
        break;
    case 7:
        j = 6;
        if (D_80172300.timer & 2) {
            j = 1;
        }
        switch (D_80172300.unk_06) {
        case 0:
            if (j == 1) {
                vs->ft4[1][D_80179770].clut = vs->ft4[0][D_80179770].clut = 0x43E;
            } else {
                vs->ft4[1][D_80179770].clut = vs->ft4[0][D_80179770].clut = 0x47E;
            }
            setXY4(&vs->ft4[0][D_80179770], 0x20, 0x73, 0x50, 0x73, 0x20, 0x7E, 0x50, 0x7E);
            setXY4(&vs->ft4[1][D_80179770], 0xEC, 0x73, 0x11C, 0x73, 0xEC, 0x7E, 0x11C, 0x7E);
            func_8005018C(D_80179768 + 0x74, &vs->ft4[0][D_80179770]);
            func_8005018C(D_80179768 + 0x74, &vs->ft4[1][D_80179770]);
            break;
        case 1:
            if (j == 1) {
                vs->ft4[1][D_80179770].clut = vs->ft4[0][D_80179770].clut = 0x43E;
            } else {
                vs->ft4[1][D_80179770].clut = vs->ft4[0][D_80179770].clut = 0x47E;
            }
            setXY4(&vs->ft4[0][D_80179770], 0x25, 0x72, 0x4B, 0x72, 0x25, 0x7E, 0x4B, 0x7E);
            setXY4(&vs->ft4[1][D_80179770], 0xEE, 0x72, 0x11B, 0x72, 0xEE, 0x7E, 0x11B, 0x7E);
            func_8005018C(D_80179768 + 0x74, &vs->ft4[0][D_80179770]);
            func_8005018C(D_80179768 + 0x74, &vs->ft4[1][D_80179770]);
            break;
        case 2:
            if (j == 1) {
                vs->ft4[1][D_80179770].clut = vs->ft4[0][D_80179770].clut = 0x43E;
            } else {
                vs->ft4[1][D_80179770].clut = vs->ft4[0][D_80179770].clut = 0x47E;
            }
            setXY4(&vs->ft4[0][D_80179770], 0xF1, 0x72, 0x117, 0x72, 0xF1, 0x7E, 0x117, 0x7E);
            setXY4(&vs->ft4[1][D_80179770], 0x22, 0x72, 0x4F, 0x72, 0x22, 0x7E, 0x4F, 0x7E);
            func_8005018C(D_80179768 + 0x74, &vs->ft4[0][D_80179770]);
            func_8005018C(D_80179768 + 0x74, &vs->ft4[1][D_80179770]);
            break;
        }
        if (!(D_801C1208 & 2)) {
            if (D_80172300.unk_06 == 1 || D_80172300.unk_06 == 2) {
                if (D_801C2120[D_80172300.unk_06 - 1] & 0xF0F0) {
                    D_80172300.unk_0A++;
                }
                if (D_8017976C % 25 == 0 || D_80172300.unk_0A == 5) {
                    if (D_80172300.unk_0A >= 4) {
                        D_80172300.unk_0A = 0;
                    }
                    obj = func_8004FDF4();
                    if (obj != NULL) {
                        obj->active = 1;
                        obj->type = 6;
                        obj->arg = D_80172300.sub;
                        obj->unk_0E = 0;
                        if (D_80172300.unk_06 == 1) {
                            x = (func_80055F1C() & 0x7F) - 7;
                        } else {
                            x = (func_80055F1C() & 0x7F) + 0xC5;
                        }
                        val = (func_80055F1C() & 0x7F) + 0x39;
                        obj->unk_AA = x;
                        obj->unk_AE = val;
                    }
                    obj = func_8004FDF4();
                    if (obj != NULL) {
                        obj->active = 1;
                        obj->type = 6;
                        obj->arg = D_80172300.sub++;
                        obj->unk_0E = 0xCC;
                        obj->unk_AA = x;
                        obj->unk_AE = val;
                    }
                }
            }
            D_80172300.timer--;
        }
        if (D_80172300.timer < 100 && ((D_801C2128[0] | D_801C2128[1]) & 0x800)) {
            D_80172300.timer = 0;
        }
        func_800107CC(p1);
        func_800107CC(p2);
        func_8004FEA0();
        func_800155B4();
        func_8003A8B0(D_80170370);
        if (D_80172300.timer == 0) {
            i = func_800491D0();
            if (D_80172300.wins[0] >= i || D_80172300.wins[1] >= i) {
                D_80172300.state = 10;
                D_80172300.timer = 0;
                D_801C005C &= ~0x800;
                if (D_80172300.unk_06 != 0) {
                    if (D_80172300.unk_06 == 1) {
                        D_801C005C &= ~0x400;
                        D_80176938[1].unk_25 = 0x71;
                        p2->flags = (p2->flags & ~1) | 0x8000;
                        if (D_80172300.unk_10 == 0 || (D_801C1208 & 0x1000)) {
                            D_80172300.unk_10 = 1;
                            D_801C005C &= ~0x1000;
                        } else if (D_80172300.unk_10 < 99) {
                            D_80172300.unk_10++;
                        }
                        p1->unk_24 = 2;
                    } else {
                        D_801C005C &= ~0x200;
                        D_80176938[0].unk_25 = 0x71;
                        p1->flags = (p1->flags & ~1) | 0x8000;
                        if (D_80172300.unk_10 == 0 || !(D_801C1208 & 0x1000)) {
                            D_80172300.unk_10 = 1;
                            D_801C005C |= 0x1000;
                        } else if (D_80172300.unk_10 < 99) {
                            D_80172300.unk_10++;
                        }
                        p2->unk_24 = 2;
                    }
                } else if (D_80172300.wins[0] >= i) {
                    if (D_80172300.wins[1] >= i) {
                        if (!(D_801C1208 & 0x1000)) {
                            p1->unk_24 = 2;
                            p2->unk_25 = 0x71;
                            D_801C005C &= ~0x400;
                            p2->flags = (p2->flags & ~1) | 0x8000;
                        } else {
                            p2->unk_24 = 2;
                            p1->unk_25 = 0x71;
                            D_801C005C &= ~0x200;
                            p1->flags = (p1->flags & ~1) | 0x8000;
                        }
                        if (D_80172300.unk_10 == 0) {
                            D_80172300.unk_10 = 1;
                        } else if (D_80172300.unk_10 < 99) {
                            D_80172300.unk_10++;
                        }
                    } else {
                        D_801C005C &= ~0x400;
                        D_80176938[1].unk_25 = 0x71;
                        p2->flags = (p2->flags & ~1) | 0x8000;
                        if (D_80172300.unk_10 == 0 || (D_801C1208 & 0x1000)) {
                            D_80172300.unk_10 = 1;
                            D_801C005C &= ~0x1000;
                        } else if (D_80172300.unk_10 < 99) {
                            D_80172300.unk_10++;
                        }
                        p1->unk_24 = 2;
                    }
                } else {
                    D_801C005C &= ~0x200;
                    D_80176938[0].unk_25 = 0x71;
                    p1->flags = (p1->flags & ~1) | 0x8000;
                    if (D_80172300.unk_10 == 0 || !(D_801C1208 & 0x1000)) {
                        D_80172300.unk_10 = 1;
                        D_801C005C |= 0x1000;
                    } else if (D_80172300.unk_10 < 99) {
                        D_80172300.unk_10++;
                    }
                    p2->unk_24 = 2;
                }
                D_801C005C |= 0x60;
            } else {
                D_80172300.state = 99;
                D_80172300.round++;
                func_800396E4();
                func_80039728(0, 0, 20);
                p1->unk_24 = 2;
                p2->unk_24 = 2;
                D_801C005C = (D_801C005C | 1) & ~0x400000;
            }
        }
        break;
    case 10:
        func_800107CC(p1);
        func_800107CC(p2);
        func_8004FEA0();
        func_800155B4();
        func_8003A8B0(D_80170370);
        if (p1->flags & 0x8000) {
            p2->unk_24 = 2;
            D_80172300.unk_20 -= D_80172300.timer;
            p1->unk_78[1] += 0x40;
        }
        if (p2->flags & 0x8000) {
            p1->unk_24 = 2;
            D_80172300.unk_22 -= D_80172300.timer;
            p2->unk_78[1] += 0x40;
        }
        if (D_80172300.timer == 0) {
            func_8003F028(0, 0xF, -1);
        }
        if (++D_80172300.timer > 20 && ((D_801C2128[0] | D_801C2128[1]) & 0x800)) {
            D_80172300.timer = 100;
        }
        if (D_80172300.timer == 19) {
            Object *o = D_80185BE0;
            for (i = 0; i < 0x6A; i++, o++) {
                o->state = 2;
            }
        }
        if (D_80172300.timer == 100) {
            D_80172300.unk_01 = 1;
            D_80172300.state = 0;
            D_80172300.unk_11 = 99;
            p1->flags &= ~8;
            p2->flags &= ~8;
            D_801C005C &= ~8;
            D_801C005C &= ~0x2000;
            D_801C005C &= ~0x80;
            D_801C005C &= ~0x400000;
            func_8004FD6C();
            func_8004EC7C();
            func_8001E7E4();
            D_801C005C |= 0x800;
        }
        break;
    case 99:
        func_800155B4();
        func_8003A8B0(D_80170370);
        if ((p1->flags & 0x80) && (p2->flags & 0x80)) {
            D_80172300.state = 2;
            func_800396E4();
            func_80039728(1, 0, 20);
            func_8003A74C(D_80170370);
            for (i = 0, val = 0x80; i < 5; i++) {
                func_800588D0(&vs->ft4[i][0]);
                func_8005881C(&vs->ft4[i][0], 0);
                vs->ft4[i][0].r0 = val;
                vs->ft4[i][0].g0 = val;
                vs->ft4[i][0].b0 = val;
                vs->ft4[i][0].tpage = func_80051DCC(2);
                vs->ft4[i][0].clut = func_80051E10(0);
                vs->ft4[i][1] = vs->ft4[i][0];
            }
            f = vs->f4;
            func_800588BC(f);
            func_8005881C(f, 1);
            vs->f4[0].r0 = 0x50;
            vs->f4[0].g0 = 0x50;
            vs->f4[0].b0 = 0x50;
            vs->f4[0].x0 = 0;
            vs->f4[0].y0 = 0;
            vs->f4[0].x1 = 0x140;
            vs->f4[0].y1 = 0;
            vs->f4[0].x2 = 0;
            vs->f4[0].y2 = 0xF0;
            vs->f4[0].x3 = 0x140;
            vs->f4[0].y3 = 0xF0;
            vs->f4[1] = vs->f4[0];
            func_80058A40(&vs->tpage[0], 1, 0, 0x40);
            vs->tpage[1] = vs->tpage[0];
        }
        func_800107CC(p1);
        func_800107CC(p2);
        break;
    }
}
