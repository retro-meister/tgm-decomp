#include "game.h"

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
} LINE_G2;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
} POLY_G3;

typedef struct {
    PlayerState *owner;
    LINE_G2 line[10][3][2];
    DR_TPAGE tpage[2];
    s32 pos[10][4][2];
    s16 cx;
    s16 cy;
    POLY_G3 poly[8][2];
} Work3D17C;

void func_800589AC(LINE_G2 *p);
void func_80058894(POLY_G3 *p);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, u16 tpage);

void func_8003D17C(Task *task) {
    Work3D17C *work = (Work3D17C *)&task->owner;
    s32 i;
    s32 j;

    task->unk_08 = 0x78;
    task->unk_0A = 0x2000;
    task->unk_0C = 0;
    task->state++;
    task->arg = func_80055F1C() & 7;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 3; j++) {
            func_800589AC(&work->line[i][j][0]);
            func_8005881C(&work->line[i][j][0], 1);
            work->line[i][j]->r0 = 0x90 - j * 48;
            work->line[i][j]->g0 = 0x48 - j * 24;
            work->line[i][j]->b0 = 0x30 - j * 16;
            work->line[i][j]->r1 = 0x90 - (j + 1) * 48;
            work->line[i][j]->g1 = 0x48 - (j + 1) * 24;
            work->line[i][j]->b1 = 0x30 - (j + 1) * 16;
            work->line[i][j][1] = work->line[i][j][0];
        }
    }
    func_80058A40(&work->tpage[0], 0, 1, 0x20);
    work->tpage[1] = work->tpage[0];
    work->cx = task->unk_AA;
    work->cy = task->unk_AE;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 4; j++) {
            work->pos[i][j][0] = func_8005FA5C((i << 12) / 10) * 10 + (work->cx << 12);
            work->pos[i][j][1] = func_8005FB2C((i << 12) / 10) * 10 + (work->cy << 12);
        }
    }
    for (i = 0; i < 8; i++) {
        func_80058894(&work->poly[i][0]);
        func_8005881C(&work->poly[i][0], 1);
        work->poly[i][1] = work->poly[i][0];
    }
    switch (func_80055F1C() & 7) {
    case 0:
    case 1:
    case 2:
    case 3:
        func_8003F028(0, 0x22, -1);
        break;
    case 4:
    case 5:
        func_8003F028(0, 0xB, -1);
        break;
    default:
        func_8003F028(0, 9, -1);
        break;
    }
}
