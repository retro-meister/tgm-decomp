#include "game.h"

typedef struct {
    SPRT sprt[2][3];
    DR_TPAGE tpage[2][3];
} SprtSet2x3;

typedef struct {
    u8 pad_00[0x0E];
    u8 unk_0E[2];
} SceneState;

extern SceneState D_80172300;
extern s32 D_8007480C[2][2];
extern SprtSet2x3 D_80185850[2];
extern s16 D_8013DA38[2];
extern s32 D_800748BC;
extern u8 *D_80179768;

s32 func_800491D0(void);
u16 func_80051E10(s32 arg0);
void func_8005018C(u8 *ot, void *prim);
void func_80048ECC(s32 arg0);
void func_800484E8(void);
void func_80048DDC(void);
void func_800486F4(void);

void func_80047BE4(void) {
    s16 i;
    s16 j;
    s16 n;
    s32 x;
    s32 y;
    u16 v;
    u8 cnt;
    s32 buf[16];
    u8 *ot;
    SprtSet2x3 *p;
    SPRT *s;

    ot = D_80179768 + 0x200;
    p = &D_80185850[D_80179770];
    n = func_800491D0();
    for (i = 0; i < 2; i++) {
        cnt = D_80172300.unk_0E[i];
        for (j = 0; j < n; j++) {
            x = i;
            y = j;
            if (y < cnt) {
                p->sprt[x][y].clut = 0x43E;
                s = &p->sprt[x][y];
                s->u0 = D_8007480C[1][0];
                s->r0 = 0xA0;
                s->g0 = 0x80;
                s->b0 = 0x80;
                s->v0 = D_8007480C[1][1];
                func_8005018C(ot, s);
            } else {
                p->sprt[x][y].clut = func_80051E10(2);
                s = &p->sprt[x][y];
                s->r0 = 0x80;
                s->g0 = 0x80;
                s->b0 = 0x80;
                func_8005018C(ot, s);
            }
            func_8005018C(ot, &p->tpage[x][y]);
        }
    }
    if (!(D_801C1208 & 0x20000)) {
        for (i = 0; i < 2; i++) {
            v = D_80176938[i].unk_9A;
            if (v & 0x100) {
                v >>= 11;
                if (v != 0) {
                    D_8013DA38[i] = v;
                }
            }
        }
    }
    if (D_801C1208 & 0x20000) {
        D_800748BC = 1;
    }
    if (D_800748BC != 0 && !(D_801C1208 & 0x20000)) {
        func_80048ECC(-1);
        func_800484E8();
        D_800748BC = 0;
    }
    if (!(D_801C1208 & 0x2000)) {
        func_80048DDC();
        func_800486F4();
    }
}
