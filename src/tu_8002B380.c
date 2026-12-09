#include "game.h"
#include "psyq.h"

void func_8004AD28(s32 x, s32 y, char *str, s32 color);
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
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
} LINE_F2;
typedef struct {
    LINE_F2 line[2];
} GridLine;
typedef struct {
    GridLine lines[49];
    s32 seq;
} Grid;
#define GRID ((Grid *)0x801E6000)
extern u32 *D_80179768;
void func_8005018C(u32 *ot, void *prim);
typedef struct {
    POLY_F4 poly[2];
} Bar;
#define BARS ((Bar *)0x801E6000)
typedef struct {
    s16 unk_00;
    s16 unk_02;
    s32 unk_04;
    u8 pad_08[0x04];
    s32 unk_0C;
    u8 pad_10[0x38];
    u16 state[8];
    s16 unk_58;
    s16 unk_5A;
    s16 unk_5C;
    s16 unk_5E;
} Process_2;
extern u8 D_80079DB8[];
extern u8 D_8007A820[];
extern u8 D_8007B844[];
void func_8003EDF4(s32 id);
void func_8003EEF4(s32 arg0, void *arg1, void *arg2, void *arg3);
extern u32 D_801711D8;
extern u32 D_80179778;
extern u32 D_801C0150;
extern u32 D_801C42A8;
void func_8004AC00(s32 x, s32 y, char *str, s32 color);
void func_80060C3C(MATRIX *m);
void func_80060CCC(MATRIX *m);
void func_80060F6C(SVECTOR *v0, VECTOR *v1, s32 *flag);
void func_8006138C(SVECTOR *r, MATRIX *m);
typedef struct {
    s16 x;
    s16 y;
} LeverPos;
typedef struct {
    s16 unk_00;
    s16 unk_02;
    s32 unk_04;
    u8 pad_08[0x04];
    s32 unk_0C;
    u8 pad_10[0x38];
    u16 state[8];
} Process_3;
typedef struct {
    u8 flags;
    u8 unk_01;
    u8 state[2];
    u8 coins[2];
    u8 credits[2];
    u8 unk_08;
    u8 unk_09;
    s16 unk_0A;
    u8 timer[2];
    u8 pad_0E[2];
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
} CoinState_2;
extern u16 D_801C212A;
void func_8006DD60(s32);
void func_8006DD90(s32);

u16 D_8007256C[] = {
    0x0010, 0x0010, 0x0020, 0x0040, 8, 0x0010, 8, 0x0010, 8, 8, 0x0080, 0x0010, 0x0080, 0x0020,
    0x0020, 0x0080, 2, 0x0010, 0x0010, 0x0020, 0x0040, 8, 0x0010, 8, 0x0010, 8, 8, 0x0080, 0x0010,
    0x0080, 0x0020, 0x0020, 0x0080, 2, 0xFFFF, 0,
};

s16 D_800725B4[] = {
    1032, 1033, 1024, 1040, 1041, 1056, 1057, 1058, 1059, 0, 4096, 0, 16384, 0, -32768, 0, 8192, 0,
    -28672, 0, 12288, 0, -16384, 0, 24576, 0,
};

s32 D_800725E8[3] = { 128, 16, 8 };

s32 D_800725F4[] = { 64, 32, 2 };

LeverPos D_80072600[8] = { { 0, 0 }, { 0, 2 }, { -1, 1 }, { 1, 1 }, { -1, 0 }, { 1, 0 }, { -1, 2 }, { 1, 2 } };

void func_8002B380(void) {
    s32 i;

    func_80059000(1);
    func_8004AD28(0xBC, 0x18, "**** I/O TEST ****", 0);
    func_8004AD28(0x94, 0xE0, "Exit .. Push Start & Select", 6);
    sprintf((char *)0x1F800000, "LEVER");
    func_8004AD28(0x78, 0x28, (char *)0x1F800000, 6);
    sprintf((char *)0x1F800000, "%d", (D_801C2128[0] >> 12) & 1);
    func_8004AD28(0x78, 0x30, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "%d", (D_801C2128[0] >> 14) & 1);
    func_8004AD28(0x78, 0x40, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "%d", (D_801C2128[0] >> 13) & 1);
    func_8004AD28(0x80, 0x38, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "%d", D_801C2128[0] >> 15);
    func_8004AD28(0x70, 0x38, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "SHOT");
    func_8004AD28(0x78, 0x58, (char *)0x1F800000, 6);
    sprintf((char *)0x1F800000, "UP     %d", (D_801C2128[0] >> 4) & 1);
    func_8004AD28(0x78, 0x60, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "DOWN   %d", (D_801C2128[0] >> 6) & 1);
    func_8004AD28(0x78, 0x68, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "RIGHT  %d", (D_801C2128[0] >> 5) & 1);
    func_8004AD28(0x78, 0x70, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "LEFT   %d", (D_801C2128[0] >> 7) & 1);
    func_8004AD28(0x78, 0x78, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "R1     %d", (D_801C2128[0] >> 3) & 1);
    func_8004AD28(0x78, 0x80, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "R2     %d", (D_801C2128[0] >> 1) & 1);
    func_8004AD28(0x78, 0x88, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "L1     %d", (D_801C2128[0] >> 2) & 1);
    func_8004AD28(0x78, 0x90, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "L2     %d", D_801C2128[0] & 1);
    func_8004AD28(0x78, 0x98, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "SELECT %d", (D_801C2128[0] >> 8) & 1);
    func_8004AD28(0x78, 0xA0, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "START  %d", (D_801C2128[0] >> 11) & 1);
    func_8004AD28(0x78, 0xA8, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "LEVER");
    func_8004AD28(0xC8, 0x28, (char *)0x1F800000, 6);
    sprintf((char *)0x1F800000, "UP     %d", (D_801C2128[1] >> 12) & 1);
    func_8004AD28(0xC8, 0x30, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "DOWN   %d", (D_801C2128[1] >> 14) & 1);
    func_8004AD28(0xC8, 0x38, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "RIGHT  %d", (D_801C2128[1] >> 13) & 1);
    func_8004AD28(0xC8, 0x40, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "LEFT   %d", D_801C2128[1] >> 15);
    func_8004AD28(0xC8, 0x48, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "SHOT");
    func_8004AD28(0xC8, 0x58, (char *)0x1F800000, 6);
    sprintf((char *)0x1F800000, "UP     %d", (D_801C2128[1] >> 4) & 1);
    func_8004AD28(0xC8, 0x60, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "DOWN   %d", (D_801C2128[1] >> 6) & 1);
    func_8004AD28(0xC8, 0x68, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "RIGHT  %d", (D_801C2128[1] >> 5) & 1);
    func_8004AD28(0xC8, 0x70, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "LEFT   %d", (D_801C2128[1] >> 7) & 1);
    func_8004AD28(0xC8, 0x78, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "R1     %d", (D_801C2128[1] >> 3) & 1);
    func_8004AD28(0xC8, 0x80, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "R2     %d", (D_801C2128[1] >> 1) & 1);
    func_8004AD28(0xC8, 0x88, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "L1     %d", (D_801C2128[1] >> 2) & 1);
    func_8004AD28(0xC8, 0x90, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "L2     %d", D_801C2128[1] & 1);
    func_8004AD28(0xC8, 0x98, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "SELECT %d", (D_801C2128[1] >> 8) & 1);
    func_8004AD28(0xC8, 0xA0, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "START  %d", (D_801C2128[1] >> 11) & 1);
    func_8004AD28(0xC8, 0xA8, (char *)0x1F800000, 0);

    if ((D_801C2128[0] & 0x900) == 0x900 || (D_801C2128[1] & 0x900) == 0x900) {
        D_801711D4->state[0]--;
        for (i = 1; i < 7; i++) {
            D_801711D4->state[i] = 0;
        }
    }
}

void func_8002BA1C(void) {
    u32 *ot;
    s32 i;
    LINE_F2 *l;
    Grid *g;
    GridLine *p;

    g = GRID;
    p = GRID->lines;
    ot = &D_80179768[0x421];
    switch (D_801711D4->state[2]) {
    case 0:
        D_801711D4->state[2] = 1;
        ((DRAWENV *)0x801E8014)->r0 = 0;
        ((DRAWENV *)0x801E8014)->g0 = 0;
        ((DRAWENV *)0x801E8014)->b0 = 0;
        ((DRAWENV *)0x801E90EC)->r0 = 0;
        ((DRAWENV *)0x801E90EC)->g0 = 0;
        ((DRAWENV *)0x801E90EC)->b0 = 0;
        SetLineF2(&g->lines[47].line[0]);
        g->lines[47].line[0].r0 = 0xFF;
        g->lines[47].line[0].g0 = 0;
        g->lines[47].line[0].b0 = 0;
        g->lines[47].line[0].x0 = 0x1FF;
        g->lines[47].line[0].y0 = 0;
        g->lines[47].line[0].x1 = 0x1FF;
        g->lines[47].line[0].y1 = 0xF0;
        g->lines[47].line[1] = g->lines[47].line[0];
        SetLineF2(&g->lines[48].line[0]);
        g->lines[48].line[0].r0 = 0xFF;
        g->lines[48].line[0].g0 = 0;
        g->lines[48].line[0].b0 = 0;
        g->lines[48].line[0].x0 = 0;
        g->lines[48].line[0].y0 = 0xEF;
        g->lines[48].line[0].x1 = 0x1FF;
        g->lines[48].line[0].y1 = 0xEF;
        g->lines[48].line[1] = g->lines[48].line[0];
        for (i = 0; i < 15; i++) {
            l = &p[i].line[0];
            SetLineF2(l);
            if (i == 0 || i == 15 || i == 2 || i == 13) {
                l->r0 = 0xFF;
                l->g0 = 0;
                l->b0 = 0;
            } else {
                l->r0 = 0xFF;
                l->g0 = 0xFF;
                l->b0 = 0xFF;
            }
            l->x0 = 0;
            l->y0 = i * 16;
            l->x1 = 0x200;
            l->y1 = i * 16;
            p[i].line[1] = *l;
        }
        for (i = 15; i < 47; i++) {
            l = &p[i].line[0];
            SetLineF2(l);
            if (i == 15 || i == 47 || i == 17 || i == 45) {
                l->r0 = 0xFF;
                l->g0 = 0;
                l->b0 = 0;
            } else {
                l->r0 = 0xFF;
                l->g0 = 0xFF;
                l->b0 = 0xFF;
            }
            l->x0 = (i - 15) * 16;
            l->y0 = 0;
            l->x1 = (i - 15) * 16;
            l->y1 = 0xF0;
            p[i].line[1] = *l;
        }
        g->seq = 0;
    case 1:
        for (i = 0; i < 49; i++, p++) {
            func_8005018C(ot, &p->line[D_80179770]);
        }
        i = D_801C2120[0] & 0xF0FA;
        if (i != 0) {
            if (i == D_8007256C[g->seq]) {
                g->seq++;
            } else {
                g->seq = 0;
            }
        }
        if (D_8007256C[g->seq] == 0xFFFF) {
            D_801859A0 |= 2;
        }
        break;
    }
    func_8004AD28(0xA0, 0x18, "5. D O T  C R O S S  H A T C H", 0);
    func_8004AD28(0xA0, 0xD8, "EXIT = 1P START & SHOT1", 0);
    if (D_801859A0 & 2) {
        func_8004AD28(0x14, 0xBD, "PUB ON", 6);
    }
    if ((D_801C2128[0] & 0x880) == 0x880) {
        D_801711D4->state[0]--;
        for (i = 1; i < 7; i++) {
            D_801711D4->state[i] = 0;
        }
    }
}

void func_8002BE24(void) {
    u32 *ot;
    s32 i;
    POLY_F4 *q;
    Bar *p;

    p = BARS;
    ot = &D_80179768[0x421];
    switch (D_801711D4->state[2]) {
    case 0:
        D_801711D4->state[2] = 1;
        ((DRAWENV *)0x801E8014)->r0 = 0;
        ((DRAWENV *)0x801E8014)->g0 = 0;
        ((DRAWENV *)0x801E8014)->b0 = 0;
        ((DRAWENV *)0x801E90EC)->r0 = 0;
        ((DRAWENV *)0x801E90EC)->g0 = 0;
        ((DRAWENV *)0x801E90EC)->b0 = 0;
        for (i = 0; i < 32; i++) {
            q = &p[i].poly[0];
            func_800588BC(q);
            q->x0 = 0x60 + i * 10;
            q->y0 = 0x3B;
            q->x1 = 0x6A + i * 10;
            q->y1 = 0x3B;
            q->x2 = 0x60 + i * 10;
            q->y2 = 0x53;
            q->x3 = 0x6A + i * 10;
            q->y3 = 0x53;
            if (i == 31) {
                p[i].poly[0].r0 = 0xFF;
                p[i].poly[0].g0 = 0;
                p[i].poly[0].b0 = 0;
            } else {
                q->r0 = i * 8;
                q->g0 = 0;
                q->b0 = 0;
            }
            p[i].poly[1] = p[i].poly[0];
        }
        for (i = 0; i < 32; i++) {
            q = &(p + i)[32].poly[0];
            func_800588BC(q);
            q->x0 = 0x60 + i * 10;
            q->y0 = 0x57;
            q->x1 = 0x6A + i * 10;
            q->y1 = 0x57;
            q->x2 = 0x60 + i * 10;
            q->y2 = 0x6F;
            q->x3 = 0x6A + i * 10;
            q->y3 = 0x6F;
            if (i == 31) {
                p[i + 32].poly[0].r0 = 0;
                p[i + 32].poly[0].g0 = 0xFF;
                p[i + 32].poly[0].b0 = 0;
            } else {
                q->r0 = 0;
                q->g0 = i * 8;
                q->b0 = 0;
            }
            p[i + 32].poly[1] = p[i + 32].poly[0];
        }
        for (i = 0; i < 32; i++) {
            q = &(p + i)[64].poly[0];
            func_800588BC(q);
            q->x0 = 0x60 + i * 10;
            q->y0 = 0x73;
            q->x1 = 0x6A + i * 10;
            q->y1 = 0x73;
            q->x2 = 0x60 + i * 10;
            q->y2 = 0x8B;
            q->x3 = 0x6A + i * 10;
            q->y3 = 0x8B;
            if (i == 31) {
                p[i + 64].poly[0].r0 = 0;
                p[i + 64].poly[0].g0 = 0;
                p[i + 64].poly[0].b0 = 0xFF;
            } else {
                q->r0 = 0;
                q->g0 = 0;
                q->b0 = i * 8;
            }
            p[i + 64].poly[1] = p[i + 64].poly[0];
        }
        for (i = 0; i < 32; i++) {
            q = &(p + i)[96].poly[0];
            func_800588BC(q);
            q->x0 = 0x60 + i * 10;
            q->y0 = 0x8F;
            q->x1 = 0x6A + i * 10;
            q->y1 = 0x8F;
            q->x2 = 0x60 + i * 10;
            q->y2 = 0xA7;
            q->x3 = 0x6A + i * 10;
            q->y3 = 0xA7;
            if (i == 31) {
                p[i + 96].poly[0].r0 = 0xFF;
                p[i + 96].poly[0].g0 = 0xFF;
                p[i + 96].poly[0].b0 = 0xFF;
            } else {
                q->r0 = i * 8;
                q->g0 = i * 8;
                q->b0 = i * 8;
            }
            p[i + 96].poly[1] = p[i + 96].poly[0];
        }
    case 1:
        for (i = 0; i < 128; i++, p++) {
            func_8005018C(ot, &p->poly[D_80179770]);
        }
        for (i = 0; i < 16; i++) {
            sprintf((char *)0x1F800000, "%x", i);
            func_8004AD28(0x6A + i * 20, 0x32, (char *)0x1F800000, 0);
        }
        for (i = 0; i < 15; i++) {
            sprintf((char *)0x1F800000, "+", i);
            func_8004AD28(0x74 + i * 20, 0x32, (char *)0x1F800000, 0);
        }
        break;
    }
    func_8004AD28(0xB8, 0x18, "4. C O L O R  T E S T", 0);
    func_8004AD28(0xA0, 0xD8, "EXIT = 1P START & SHOT1", 0);
    func_8004AD28(0x30, 0x43, "RED", 2);
    func_8004AD28(0x30, 0x5F, "GREEN", 6);
    func_8004AD28(0x30, 0x7B, "BLUE", 4);
    func_8004AD28(0x30, 0x97, "WHITE", 0);
    if ((D_801C2128[0] & 0x880) == 0x880) {
        D_801711D4->state[0]--;
        for (i = 1; i < 7; i++) {
            D_801711D4->state[i] = 0;
        }
    }
}

void func_8002C374(void) {
    s32 i;

    func_8004AD28(0xA0, 0x18, "3. S O U N D  T E S T", 0);
    func_8004AD28(0xA0, 0xD8, "EXIT = 1P START & SHOT1", 0);
    func_8004AD28(0xA8, 0x64, "CODE +01 = 1P UP", 0);
    func_8004AD28(0xA8, 0x6E, "CODE -01 = 1P DOWN", 0);
    func_8004AD28(0xA8, 0x78, "CODE +10 = 1P RIGHT", 0);
    func_8004AD28(0xA8, 0x82, "CODE -10 = 1P LEFT", 0);
    func_8004AD28(0xA8, 0x8C, "REQUEST  = 1P SHOT1", 0);
    func_8004AD28(0xA8, 0x96, "STOP     = 1P SHOT2", 0);
    switch ((*(Process_2 * *)&D_801711D4)->state[1]) {
    case 0:
        (*(Process_2 * *)&D_801711D4)->state[1]++;
        (*(Process_2 * *)&D_801711D4)->unk_58 = 0;
        (*(Process_2 * *)&D_801711D4)->unk_5A = 0;
        func_8003EEF4(0, D_8007A820, D_8007B844, D_80079DB8);
    case 1:
        if ((D_801C2120[0] & 0x1000) && !(D_801C2128[0] & 0xE000)) {
            (*(Process_2 * *)&D_801711D4)->unk_58++;
            if ((*(Process_2 * *)&D_801711D4)->unk_58 >= 9) {
                (*(Process_2 * *)&D_801711D4)->unk_58 = 0;
            }
        }
        if ((D_801C2120[0] & 0x4000) && !(D_801C2128[0] & 0xB000)) {
            (*(Process_2 * *)&D_801711D4)->unk_58--;
            if ((*(Process_2 * *)&D_801711D4)->unk_58 < 0) {
                (*(Process_2 * *)&D_801711D4)->unk_58 = 8;
            }
        }
        if ((D_801C2120[0] & 0x2000) && !(D_801C2128[0] & 0xD000)) {
            (*(Process_2 * *)&D_801711D4)->unk_58 += 10;
            if ((*(Process_2 * *)&D_801711D4)->unk_58 >= 9) {
                (*(Process_2 * *)&D_801711D4)->unk_58 = 8;
            }
        }
        if ((D_801C2120[0] & 0x8000) && !(D_801C2128[0] & 0x7000)) {
            (*(Process_2 * *)&D_801711D4)->unk_58 -= 10;
            if ((*(Process_2 * *)&D_801711D4)->unk_58 < 0) {
                (*(Process_2 * *)&D_801711D4)->unk_58 = 0;
            }
        }
        if (D_801C2120[0] & 0x80) {
            func_8003EDF4(D_800725B4[(*(Process_2 * *)&D_801711D4)->unk_58]);
        }
        if (D_801C2120[0] & 0x10) {
            func_8003EDF4(0);
        }
        sprintf((char *)0x1F800000, "SOUND CODE No.  %d", (*(Process_2 * *)&D_801711D4)->unk_58);
        func_8004AD28(0xA8, 0x40, (char *)0x1F800000, 0);
        break;
    }
    if ((D_801C2128[0] & 0x880) == 0x880) {
        (*(Process_2 * *)&D_801711D4)->state[0]--;
        for (i = 1; i < 7; i++) {
            (*(Process_2 * *)&D_801711D4)->state[i] = 0;
        }
        func_8003EDF4(0);
    }
}

void func_8002C6F8(void) {
    u16 *sp = (u16 *)0x1F800000;
    s32 i;

    func_8004AD28(0xA8, 0x18, "6 . G A M E   D A T A", 0);
    func_8004AD28(0xA0, 0xD8, "EXIT = 1P START & SHOT1", 0);
    if (D_801711D8 != 0) {
        sp[0] = D_801C42A8 / D_801711D8;
    } else {
        sp[0] = 0;
    }
    sp[2] = sp[0] / 3600;
    sp[1] = (sp[0] - sp[2] * 3600) / 60;
    sp[0] = sp[0] - sp[2] * 3600 - sp[1] * 60;
    sprintf((char *)0x1F800000, "AVERAGE  TIME     %02d:%02d:%02d", sp[2], sp[1], sp[0]);
    func_8004AD28(0x98, 0x30, (char *)0x1F800000, 0);
    if (D_801C0150 != 0) {
        sp[0] = D_80179778 / D_801C0150;
    } else {
        sp[0] = 0;
    }
    sp[2] = sp[0] / 3600;
    sp[1] = (sp[0] - sp[2] * 3600) / 60;
    sp[0] = sp[0] - sp[2] * 3600 - sp[1] * 60;
    sprintf((char *)0x1F800000, "AVERAGE  TIME(VS) %02d:%02d:%02d", sp[2], sp[1], sp[0]);
    func_8004AD28(0x98, 0x40, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "COIN     COUNTER    %06d", D_80172378.unk_10);
    func_8004AD28(0x98, 0x50, (char *)0x1F800000, 0);
    sprintf((char *)0x1F800000, "SERVICE  COUNTER    %06d", D_80172378.unk_14);
    func_8004AD28(0x98, 0x60, (char *)0x1F800000, 0);
    if (D_801C0068.region != 4 && D_801C0068.region != 5) {
        sprintf((char *)0x1F800000, "FREEPLAY COUNTER    %06d", D_80172378.unk_18);
        func_8004AD28(0x98, 0x70, (char *)0x1F800000, 0);
    }
    if ((D_801C2128[0] & 0x880) == 0x880) {
        D_801711D4->state[0]--;
        for (i = 1; i < 7; i++) {
            D_801711D4->state[i] = 0;
        }
    }
}

void func_8002CA34(void) {
    SVECTOR rot;
    SVECTOR pos;
    VECTOR out;
    MATRIX mat;
    s32 flag;
    s32 i;

    switch (D_801711D4->state[3]) {
    case 0:
        D_801711D4->state[3]++;
        break;
    case 1:
        out.vx = 0;
        out.vy = 0;
        out.vz = -0x3C;
        rot.vz = 0;
        rot.vy = 0;
        rot.vx = 0;
        mat.t[2] = 0;
        mat.t[1] = 0;
        mat.t[0] = 0;
        sprintf((char *)0x1F800000, "%04X, %04X, %04X", (u16)out.vx, (u16)out.vy, (u16)out.vz);
        func_8004AC00(0x20, 0x30, (char *)0x1F800000, 0);
        pos.vy = 0x18;
        pos.vx = 0;
        pos.vz = -0x38;
        for (i = 0; i < 8; i++) {
            rot.vz = i * 0x200;
            func_8006138C(&rot, &mat);
            func_80060C3C(&mat);
            func_80060CCC(&mat);
            func_80060F6C(&pos, &out, &flag);
            sprintf((char *)0x1F800000, "%04X, %04X, %04X", (u16)out.vx, (u16)out.vy, (u16)out.vz);
            func_8004AD28(0x20, 0x40 + i * 8, (char *)0x1F800000, 0);
        }
        pos.vy = 0x38;
        pos.vx = 0;
        pos.vz = -0x18;
        for (i = 0; i < 8; i++) {
            rot.vz = i * 0x200;
            func_8006138C(&rot, &mat);
            func_80060C3C(&mat);
            func_80060CCC(&mat);
            func_80060F6C(&pos, &out, &flag);
            sprintf((char *)0x1F800000, "%04X, %04X, %04X", (u16)out.vx, (u16)out.vy, (u16)out.vz);
            func_8004AD28(0xB8, 0x40 + i * 8, (char *)0x1F800000, 0);
        }
        pos.vy = 0x4E;
        pos.vx = 0;
        pos.vz = 0x9C;
        for (i = 0; i < 8; i++) {
            rot.vz = i * 0x200;
            func_8006138C(&rot, &mat);
            func_80060C3C(&mat);
            func_80060CCC(&mat);
            func_80060F6C(&pos, &out, &flag);
            sprintf((char *)0x1F800000, "%04X, %04X, %04X", (u16)out.vx, (u16)out.vy, (u16)out.vz);
            func_8004AD28(0x150, 0x40 + i * 8, (char *)0x1F800000, 0);
        }
        break;
    }
    if (((D_801C2128[0] & 0x900) == 0x900) || ((D_801C2128[1] & 0x900) == 0x900)) {
        D_801711D4->state[0]--;
        for (i = 1; i < 7; i++) {
            D_801711D4->state[i] = 0;
        }
    }
}

void func_8002CD10(void) {
    u8 lever[8];
    u32 dip;
    s32 bit;
    s32 pad;
    s32 i;
    s32 on;
    u8 up, down, left, right;
    u8 up2, down2, left2, right2;

    func_80059000(1);
    func_8004AD28(0xA0, 0x18, "1 . I N P U T   T E S T", 0);
    func_8004AD28(0xA0, 0xD8, "EXIT = 1P START & SHOT1", 0);
    func_8004AD28(0x40, 0x28, "SERVICE", 6);
    func_8004AD28(0x40, 0x30, "TEST", 6);
    func_8004AD28(0xC0, 0x40, "1P", 2);
    func_8004AD28(0x160, 0x40, "2P", 2);
    func_8004AD28(0x40, 0x48, "COIN", 6);
    func_8004AD28(0x40, 0x50, "START", 6);
    func_8004AD28(0x40, 0x60, "LEVER", 6);
    func_8004AD28(0x40, 0x80, "SHOT", 6);
    dip = func_8006DCC8();
    sprintf((char *)0x1F800000, "%d", (dip & 0x20) != 0);
    func_8004AD28(0xC8, 0x28, (char *)0x1F800000, ((dip & 0x20) != 0) * 2);
    sprintf((char *)0x1F800000, "%d", (dip & 0x10) != 0);
    func_8004AD28(0xC8, 0x30, (char *)0x1F800000, ((dip & 0x10) != 0) * 2);
    bit = dip & 1;
    sprintf((char *)0x1F800000, "%d", bit);
    func_8004AD28(0xC8, 0x48, (char *)0x1F800000, bit * 2);
    sprintf((char *)0x1F800000, "%d", (dip >> 1) & 1);
    func_8004AD28(0x168, 0x48, (char *)0x1F800000, dip & 2);

    pad = D_801C2128[0];
    up = (pad & 0x1000) != 0;
    down = (pad & 0x4000) != 0;
    left = (pad & 0x8000) != 0;
    right = (pad & 0x2000) != 0;
    lever[0] = up;
    lever[1] = down;
    lever[2] = left;
    lever[3] = right;
    lever[4] = up & left;
    up = lever[5] = up & right;
    left = lever[6] = down & left;
    down = lever[7] = down & right;
    if (lever[4]) {
        lever[0] = lever[2] = 0;
    }
    if (lever[5]) {
        lever[0] = lever[3] = 0;
    }
    if (lever[6]) {
        lever[1] = lever[2] = 0;
    }
    if (lever[7]) {
        lever[1] = lever[3] = 0;
    }
    for (i = 0; i < 8; i++) {
        sprintf((char *)0x1F800000, "%d", lever[i]);
        func_8004AD28((D_80072600[i].x + 0x18) * 8, (D_80072600[i].y + 0xC) * 8, (char *)0x1F800000, (lever[i] != 0) * 2);
    }

    pad = D_801C2128[1];
    up2 = (pad & 0x1000) != 0;
    down2 = (pad & 0x4000) != 0;
    left2 = (pad & 0x8000) != 0;
    right2 = (pad & 0x2000) != 0;
    lever[0] = up2;
    lever[1] = down2;
    lever[2] = left2;
    lever[3] = right2;
    lever[4] = up2 & left2;
    up2 = lever[5] = up2 & right2;
    left2 = lever[6] = down2 & left2;
    down2 = lever[7] = down2 & right2;
    if (lever[4]) {
        lever[0] = lever[2] = 0;
    }
    if (lever[5]) {
        lever[0] = lever[3] = 0;
    }
    if (lever[6]) {
        lever[1] = lever[2] = 0;
    }
    if (lever[7]) {
        lever[1] = lever[3] = 0;
    }
    for (i = 0; i < 8; i++) {
        sprintf((char *)0x1F800000, "%d", lever[i]);
        func_8004AD28((D_80072600[i].x + 0x2C) * 8, (D_80072600[i].y + 0xC) * 8, (char *)0x1F800000, (lever[i] != 0) * 2);
    }

    pad = D_801C2128[0] & 0xFA;
    for (i = 0; i < 3; i++) {
        on = (pad & D_800725E8[i]) > 0;
        sprintf((char *)0x1F800000, "%d", on);
        func_8004AD28((i % 3 + 0x17) * 8, (i / 3 + 0x10) * 8, (char *)0x1F800000, on * 2);
    }
    on = (D_801C2128[0] >> 11) & 1;
    sprintf((char *)0x1F800000, "%d", on);
    func_8004AD28(0xC8, 0x50, (char *)0x1F800000, on * 2);

    pad = D_801C2128[1] & 0xFA;
    for (i = 0; i < 3; i++) {
        on = (pad & D_800725E8[i]) > 0;
        sprintf((char *)0x1F800000, "%d", on);
        func_8004AD28((i % 3 + 0x2B) * 8, (i / 3 + 0x10) * 8, (char *)0x1F800000, on * 2);
    }
    on = (D_801C2128[1] >> 11) & 1;
    sprintf((char *)0x1F800000, "%d", on);
    func_8004AD28(0x168, 0x50, (char *)0x1F800000, on * 2);

    if ((D_801C2128[0] & 0x880) == 0x880) {
        D_801711D4->state[0]--;
        for (pad = 1; pad < 7; pad++) {
            D_801711D4->state[pad] = 0;
        }
    }
}

void func_8002D2C0(void) {
    s32 i;

    func_8004AD28(0x98, 0x18, "2 . O U T P U T   T E S T", 0);
    func_8004AD28(0x90, 0x38, "COIN LOCK 1P      (1P SHOT1)", 0);
    func_8004AD28(0x90, 0x48, "COIN LOCK 2P      (2P SHOT1)", 0);
    func_8004AD28(0x90, 0x60, "ELECTRIC COUNTER  (1P SHOT2)", 0);
    func_8004AD28(0xA0, 0xD8, "EXIT = 1P START & SHOT1", 0);

    switch ((*(Process_3 * *)&D_801711D4)->state[2]) {
    case 0:
        (*(Process_3 * *)&D_801711D4)->state[2]++;
        func_8006DD60(2);
        func_8006DD60(0x20);
    case 1:
        if (D_801C2128[0] & 0x80) {
            func_8006DD90(2);
        } else {
            func_8006DD60(2);
        }
        if (D_801C212A & 0x80) {
            func_8006DD90(0x20);
        } else {
            func_8006DD60(0x20);
        }
        switch ((*(CoinState_2 *)&D_80172378).state[0]) {
        case 0:
            if (D_801C2128[0] & 0x10) {
                (*(CoinState_2 *)&D_80172378).state[0] = 1;
                (*(CoinState_2 *)&D_80172378).timer[0] = 50;
            }
            break;
        case 1:
            if (!(D_801C2128[0] & 0x10)) {
                (*(CoinState_2 *)&D_80172378).state[0] = 0;
                (*(CoinState_2 *)&D_80172378).unk_0A++;
                if ((*(CoinState_2 *)&D_80172378).coins[0] < 0xFF) {
                    (*(CoinState_2 *)&D_80172378).coins[0]++;
                }
            }
            if (--(*(CoinState_2 *)&D_80172378).timer[0] == 0) {
                (*(CoinState_2 *)&D_80172378).state[0]++;
            }
            break;
        case 2:
            if (!(D_801C2128[0] & 0x10)) {
                (*(CoinState_2 *)&D_80172378).state[0] = 0;
            }
            break;
        }
        break;
    }

    if ((D_801C2128[0] & 0x880) == 0x880) {
        func_8006DD90(2);
        func_8006DD90(0x20);
        (*(Process_3 * *)&D_801711D4)->state[0]--;
        for (i = 1; i < 7; i++) {
            (*(Process_3 * *)&D_801711D4)->state[i] = 0;
        }
    }
}
