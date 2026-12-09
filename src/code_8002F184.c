#include "game.h"
MATRIX *D_801C2148;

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
s32 D_80179478;
s16 D_8017947C[130];
void func_8004FF24(s32 addr, s16 x, s16 y, s32 clut);
extern u8 *D_80179768;
void func_80031010(MATRIX *m);
void func_80031210(s32 x, s32 y, s32 z);
void func_80031250(s32 x, s32 y, s32 z);
void func_800313D8(s32 angle, u8 axis);
void func_8006038C(MATRIX *a, MATRIX *b, MATRIX *c);
void func_80060C3C(MATRIX *m);
void func_80060CCC(MATRIX *m);
void func_80050BD0(s32 obj, void *ot, s32 idx);
MATRIX D_80179788;
#define SCRATCH_MTX ((MATRIX *)0x1F800200)
extern u16 D_801C1210[2];
void func_8002F218(void);
void func_8002F408(void);
void func_8002F5A0(void);
void func_8002F6B8(s32 obj, s32 idx, u16 *angles);

u8 D_800727DC[][3] = {
    { 0xC8, 0x78, 0x50 },
    { 0, 0, 0 },
    { 0, 0xA0, 0x46 },
    { 0, 0, 0x80 },
    { 0, 0, 0 },
    { 0, 0x40, 0 },
    { 0, 0x80, 0xFF },
    { 0, 0, 0 },
};

char D_800727F4[][0x10] = {
    { 0, 0, 0, 0, 0, 2, 0, 1, 0, 0, -27, 1, -128, 50, 0, 0 },
    { -64, 3, 0, 1, 0, 0, -26, 1, 0, 7, 0, 0, -32, 3, 0, 1 },
    { 16, 0, -26, 1, -1, -1, -1, -1, 0, 0, 0, 0, 0, 0, 0, 0 },
};

s32 D_80072824[] = {
    0, 24576960, 31850496, 6184, 29033408, 31850512, 12368, 16778176, 31850496, 15764, 16778190,
    31850496, 19160, 16778218, 31850512, 22556, 16778204, 31850512, -1, 0, 0,
};

s32 D_80072878[] = {
    0, 16778176, 31850496, 3264, 24642496, 31850560, 5888, 16778212, 31850512, 6912, 16778224,
    31850512, 7696, 22021072, 31850512, 8560, 22021056, 31850512, 9016, 22021063, 31850512, -1, 0,
    0,
};

s32 D_800728D8[] = { 0, 16778176, 31850496, 8256, 25166784, 31850528, 9472, 16778208, 31850512, -1, 0, 0 };

s32 D_80072908[] = {
    0, 16778176, 31850496, 2952, 16778195, 31850512, 4336, 16778210, 31850528, 6272, 21758912,
    31850544, 11036, 16778228, 31850560, -1, 0, 0,
};

s32 D_80072950[] = {
    0, 16778176, 31850496, 3264, 22021056, 31850528, 5376, 22021056, 31850544, 7488, 22021056,
    31850560, 9600, 16778196, 31850512, 12864, 22021072, 31850528, 14976, 22021072, 31850544, 17088,
    22021072, 31850560, -1, 0, 0,
};

s32 D_800729BC[] = {
    0, 16777728, 31784960, 1792, 21496320, 31784960, 3584, 26214912, 31784960, 5376, 16778176,
    31850496, 15296, 16778204, 31850512, -1, 0, 0,
};

BgTim *D_80072A04[] = { D_800727F4, D_80072824, D_80072878, D_800728D8, D_80072908, D_80072950, D_800729BC };

void *D_80072A20[] = { (void *)0x801D8C70, (void *)0x801D9690, (void *)0x801DA024, (void *)0x801DAA44 };

void func_8002F184(void) {
    for (;;) {
        while (D_801C1208 & 0x40) {
            func_8005186C();
        }
        func_8002F218();
        for (;;) {
            do {
                func_8005186C();
            } while (D_801C1208 & 1);
            if (D_801C1208 & 0x40) {
                break;
            }
            func_8002F408();
        }
    }
}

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

    switch (D_80172300.unk_0C) {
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

void func_8002F408(void) {
    func_80031010(NULL);
    func_80031210(0, -40, -400);
    func_80031250(200, 200, 200);
    func_800313D8(0x800, 'x');
    func_8006038C(D_801C2150, D_801C1218, D_801C2148);
    func_80060C3C(D_801C2148);
    func_80060CCC(D_801C2148);
    switch (D_80172300.unk_0C) {
    case 0:
        func_80050BD0(0x801CEEC4, D_80179768 + 0x170, D_80179770);
        break;
    case 1:
        func_80050BD0(0x801CF564, D_80179768 + 0x170, D_80179770);
        func_8002F5A0();
        break;
    case 2:
        func_80050BD0(0x801CB604, D_80179768 + 0x170, D_80179770);
        break;
    case 3:
        func_80050BD0(0x801CC744, D_80179768 + 0x170, D_80179770);
        break;
    case 4:
        func_80050BD0(0x801CBD60, D_80179768 + 0x170, D_80179770);
        break;
    case 5:
        func_80050BD0(0x801CDB04, D_80179768 + 0x170, D_80179770);
        func_8002F6B8(0x801D8C40, 0, D_8017947C);
        func_8002F6B8(0x801DBBD8, 1, D_8017947C);
        break;
    case 6:
        func_80050BD0(0x801CF284, D_80179768 + 0x170, D_80179770);
        break;
    }
}

void func_8002F5A0(void) {
    MATRIX *m = (MATRIX *)0x1F800200;
    s32 i;

    for (i = 0; i < 4; i++) {
        D_8017947C[i] += 0x80;
        *m = D_80179788;
        m->t[1] = func_8005FB2C((s16)D_8017947C[i]) * 7 >> 12;
        func_8006038C(D_801C2148, m, m);
        func_80060CCC(m);
        func_80050BD0(D_80072A20[i], D_80179768 + 0x170, D_80179770);
    }
}

void func_8002F6B8(s32 obj, s32 idx, u16 *angles) {
    *SCRATCH_MTX = D_80179788;
    if (!(D_801C1208 & 3)) {
        angles[idx] = (angles[idx] + 0x80) & 0xFFF;
    }
    SCRATCH_MTX->t[1] = func_8005FB2C((s16)angles[idx]) * 8 >> 12;
    func_8006038C(D_801C2148, SCRATCH_MTX, SCRATCH_MTX);
    func_80060CCC(SCRATCH_MTX);
    func_80050BD0(obj, D_80179768 + 0x170, D_80179770);
}

void func_8002F7D0(void) {
}

s32 func_8002F7D8(s32 pad, s32 val, s32 min, s32 max) {
    u16 btn = D_801C1210[pad & 1];

    if (pad & 2) {
        if (btn & 0x4000) {
            val--;
        }
        if (btn & 0x1000) {
            val++;
        }
    } else {
        if (btn & 0x8000) {
            val--;
        }
        if (btn & 0x2000) {
            val++;
        }
    }
    if (val < min) {
        val = min;
    }
    if (val > max) {
        val = max;
    }
    return val;
}
