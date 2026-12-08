#include "game.h"

typedef struct {
    SPRT a[10];
    SPRT b[10];
    SPRT c;
    SPRT d[2];
    DR_TPAGE tpage0;
    DR_TPAGE tpage1;
    DR_TPAGE tpage2;
} Panel;

typedef struct {
    u16 active;
    s16 x;
    s16 y;
} PanelPos;

typedef struct {
    s16 w;
    s16 h;
    s16 u;
    s16 v;
} SprDef;

extern Panel D_8012B058[2];
extern PanelPos D_80072294[4][10];
extern SprDef D_80072244[10];
extern u8 D_80172310;
extern PlayerState D_80176EE0;
extern u8 *D_80179768;

void func_8005018C(u8 *ot, void *prim);
void func_80028D50(u8 arg0);
void func_800292E4(u8 arg0);
u16 func_80051E48(s32 a, s32 b);
u16 func_80058678(s32 x, s32 y);

void func_800296A4(u8 arg0) {
    PanelPos *pos1;
    PanelPos *pos2;
    SPRT *a;
    SPRT *b;
    u8 *ot;
    PlayerState *p;
    s32 i;
    u16 u;
    u16 v;
    s32 m;
    s32 off;

    ot = D_80179768 + 0x190;
    func_80028D50(arg0);
    pos1 = D_80072294[arg0 << 1];
    pos2 = D_80072294[(arg0 << 1) + 1];
    a = D_8012B058[D_80179770].a;
    p = &D_80176938[0];
    b = D_8012B058[D_80179770].b;
    if (arg0 == 0 && (D_801C1208 & 0x400)) {
        p = &D_80176EE0;
        pos1 = D_80072294[1];
    }
    if (D_80172310 != 0) {
        func_8005018C(ot, &D_8012B058[D_80179770].c);
    }
    if (!(D_801C1208 & 8)) {
        func_800292E4(arg0);
    }
    for (i = 0; i < 10; i++, a++, b++, pos1++, pos2++) {
        if (pos1->active != 0) {
            if (i == 2) {
                if (p->grade >= 18) {
                    u = 0xBE;
                    v = 0x41;
                    a->clut = 0x7C0C;
                } else {
                    off = 0;
                    if (p->grade != 0) {
                        off = (u16)(p->grade % 9) * 28;
                    }
                    v = D_80072244[2].v;
                    u = D_80072244[2].u + off;
                    m = p->grade % 9;
                    if (p->grade >= 9) {
                        v += 0x1A;
                        a->clut = ((m + 0x1E7) << 6) | 0xC;
                    } else {
                        a->clut = func_80051E48(0, m);
                    }
                    if (p->flags & 0x800000) {
                        a->clut = ((m + 0x1E7) << 6) | 0xC;
                    }
                }
                a->u0 = u;
                a->v0 = v;
            } else if (D_80072C84[p->unk_62] / 0x10000 >= 20 || (p->flags & 0x800000)) {
                a->clut = func_80058678(0x3E0, 0x10);
            } else {
                a->clut = D_8012B04A;
            }
            func_8005018C(ot, a);
        }
        if (arg0 != 0 && pos2->active != 0) {
            if (i == 2) {
                if (D_80176EE0.grade >= 18) {
                    u = 0xBE;
                    v = 0x41;
                    b->clut = 0x7C0C;
                } else {
                    off = 0;
                    if (D_80176EE0.grade != 0) {
                        off = (u16)(D_80176EE0.grade % 9) * 28;
                    }
                    v = D_80072244[2].v;
                    u = D_80072244[2].u + off;
                    m = D_80176EE0.grade % 9;
                    if (D_80176EE0.grade >= 9) {
                        v += 0x1A;
                        b->clut = ((m + 0x1E7) << 6) | 0xC;
                    } else {
                        b->clut = func_80051E48(0, m);
                    }
                    if (D_80176EE0.flags & 0x800000) {
                        b->clut = ((m + 0x1E7) << 6) | 0xC;
                    }
                }
                b->u0 = u;
                b->v0 = v;
            } else if (D_80072C84[D_80176EE0.unk_62] / 0x10000 >= 20 || (D_80176EE0.flags & 0x800000)) {
                b->clut = func_80058678(0x3E0, 0x10);
            } else {
                b->clut = D_8012B04A;
            }
            func_8005018C(ot, b);
        }
    }
    func_8005018C(ot, &D_8012B058[D_80179770].tpage2);
}
