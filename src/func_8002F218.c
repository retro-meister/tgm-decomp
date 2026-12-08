#include "game.h"

typedef struct {
    u8 unk_00;
    u8 pad_01[0x0B];
    u8 unk_0C;
} SceneState;

typedef struct {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    u8 dr_env[0x40];
} DRAWENV;

typedef struct {
    s32 offset;
    s16 x;
    s16 y;
    s16 cx;
    s16 cy;
} BgTim;

extern SceneState D_80172300;
extern u8 D_800727DC[][3];
extern char D_800727F4[][0x10];
extern BgTim *D_80072A04[];
extern s32 D_80179478;
extern s16 D_8017947C[];

void func_8004FF24(s32 addr, s16 x, s16 y, s32 clut);

void func_8002F218(void) {
    BgTim *tim;
    s32 *p;
    s32 i;

    func_8003F4F4((void *)0x801C9000, D_800727F4[D_80172300.unk_0C]);
    for (tim = D_80072A04[D_80172300.unk_0C]; (i = tim->offset) >= 0; tim++) {
        func_8004FF24(i + 0x801C9000, tim->x, tim->y, (tim->cy << 6) | (((u16)tim->cx >> 4) & 0x3F));
    }
    ((DRAWENV *)0x801E8014)->r0 = D_800727DC[D_80172300.unk_0C][0];
    ((DRAWENV *)0x801E8014)->g0 = D_800727DC[D_80172300.unk_0C][1];
    ((DRAWENV *)0x801E8014)->b0 = D_800727DC[D_80172300.unk_0C][2];
    ((DRAWENV *)0x801E90EC)->r0 = D_800727DC[D_80172300.unk_0C][0];
    ((DRAWENV *)0x801E90EC)->g0 = D_800727DC[D_80172300.unk_0C][1];
    ((DRAWENV *)0x801E90EC)->b0 = D_800727DC[D_80172300.unk_0C][2];

    p = &D_80179478;
    i = 0x41;
    do {
        *p++ = 0;
    } while (--i != 0);

    switch (D_8017230C) {
    case 1:
        D_8017947C[0] = -0x800;
        D_8017947C[2] = -0x200;
        D_8017947C[1] = 0;
        D_8017947C[3] = 0x300;
        break;
    case 5:
        D_8017947C[0] = -0x800;
        D_8017947C[1] = 0;
        break;
    }
}
