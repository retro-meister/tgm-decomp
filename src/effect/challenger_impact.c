#include "game.h"

typedef struct {
    u8 state;
    u8 pad_01[7];
    LINE_G2 line[2];
} ImpactLine;

typedef struct {
    u8 state;
    u8 unused_01;
    u8 pad_02[6];
    POLY_FT4 poly[2];
} ImpactShard;

typedef struct {
    PlayerState *owner;
    ImpactLine a[27];
    ImpactShard b[8];
    DR_TPAGE tpage[2];
} ChallengerImpactWork;

void SetLineG2(LINE_G2 *p);
typedef struct {
    u8 state;
    u8 angle;
    u8 pad_02[2];
    s32 speed;
    LINE_G2 line[2];
} Spark;

typedef struct {
    u8 state;
    u8 unused_01;
    u8 angle;
    u8 pad_03;
    s32 speed;
    POLY_FT4 poly[2];
} Flare;

void Effect_ChallengerImpactInit(Task *task);
void Effect_ChallengerImpactUpdate(Task *task);

void Effect_ChallengerImpact(Task *task) {
    switch (task->state) {
    case 0:
        Effect_ChallengerImpactInit(task);
        break;
    case 1:
        Effect_ChallengerImpactUpdate(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        Object_Free(task);
        break;
    }
}

void Effect_ChallengerImpactInit(Task *task) {
    ChallengerImpactWork *work = (ChallengerImpactWork *)&task->owner;
    ImpactLine *a;
    ImpactShard *b;
    s32 i;

    task->state++;
    for (i = 0; i < 27; i++) {
        a = &work->a[i];
        a->state = 0;
        SetLineG2(&a->line[0]);
        SetSemiTrans(&a->line[0], 1);
        a->line[1] = a->line[0];
    }
    for (i = 0; i < 8; i++) {
        b = &work->b[i];
        b->state = 0;
        b->unused_01 = 0;
        SetPolyFT4(&b->poly[0]);
        SetSemiTrans(&b->poly[0], 1);
        b->poly[0].r0 = 0xC0;
        b->poly[0].g0 = 0x20;
        b->poly[0].tpage = 0x25;
        b->poly[0].b0 = 0;
        b->poly[0].clut = 0x2014;
        b->poly[0].u0 = 0;
        b->poly[0].v0 = 0x64;
        b->poly[0].u1 = 0x13;
        b->poly[0].v1 = 0x64;
        b->poly[0].u2 = 0;
        b->poly[0].v2 = 0x77;
        b->poly[0].u3 = 0x13;
        b->poly[0].v3 = 0x77;
        b->poly[1] = b->poly[0];
    }
    SetDrawTPage(&work->tpage[0], 0, 1, 0x20);
    work->tpage[1] = work->tpage[0];
}

void Effect_ChallengerImpactUpdate(Task *task) {
    ChallengerImpactWork *work = (ChallengerImpactWork *)&task->owner;
    Spark *a;
    Flare *b;
    s32 i;
    s32 ang;
    s16 spd;

    for (i = 0; i < 27; i++) {
        a = &work->a[i];
        switch (a->state) {
        case 0:
            a->state = 1;
            a->angle = rand() & 0x3F;
            a->speed = ((rand() & 0x1F) + 8) << 12;
            a->line[0].r0 = 0xFF;
            a->line[0].g0 = 0xEF;
            a->line[0].b0 = 0x10;
            a->line[0].r1 = 0xFF;
            a->line[0].g1 = 0xEF;
            a->line[0].b1 = 0x10;
            a->line[0].x0 = a->line[0].x1 = 0xA0;
            a->line[0].y0 = a->line[0].y1 = 0x78;
            a->line[1] = a->line[0];
            break;
        case 1:
            if (g_db_index == 0) {
                a->line[g_db_index].r1 = a->line[g_db_index].r0;
                a->line[g_db_index].g1 = a->line[g_db_index].g0;
                a->line[g_db_index].b1 = a->line[g_db_index].b0;
                a->line[g_db_index].x1 = a->line[g_db_index].x0;
                a->line[g_db_index].y1 = a->line[g_db_index].y0;
                a->line[g_db_index].r0 += (0x64 - a->line[g_db_index].r0) >> 4;
                a->line[g_db_index].g0 += (0xA - a->line[g_db_index].g0) >> 2;
                a->line[g_db_index].b0 += -a->line[g_db_index].b0 >> 2;
                a->speed += -a->speed >> 5;
                if ((a->speed >> 12) <= 0) {
                    a->state = 2;
                }
                ang = a->angle << 6;
                spd = a->speed >> 12;
                a->line[g_db_index].x0 += spd * rsin(ang) / 4096;
                a->line[g_db_index].y0 += spd * rcos(ang) / 4096;
            } else {
                a->line[g_db_index].r0 = a->line[g_db_index - 1].r0;
                a->line[g_db_index].g0 = a->line[g_db_index - 1].g0;
                a->line[g_db_index].b0 = a->line[g_db_index - 1].b0;
                a->line[g_db_index].r1 = a->line[g_db_index - 1].r1;
                a->line[g_db_index].g1 = a->line[g_db_index - 1].g1;
                a->line[g_db_index].b1 = a->line[g_db_index - 1].b1;
                a->line[g_db_index].x0 = a->line[g_db_index - 1].x0;
                a->line[g_db_index].y0 = a->line[g_db_index - 1].y0;
                a->line[g_db_index].x1 = a->line[g_db_index - 1].x1;
                a->line[g_db_index].y1 = a->line[g_db_index - 1].y1;
            }
            Ot_AddPrim(&g_db->ot[5], &a->line[g_db_index]);
            break;
        case 2:
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        b = &work->b[i];
        switch (b->state) {
        case 0:
            b->state = 1;
            b->angle = rand() & 0x3F;
            b->speed = ((rand() & 0x3F) + 8) << 12;
            b->poly[0].r0 = 0xFF;
            b->poly[0].g0 = 0x50;
            b->poly[0].b0 = 0x20;
            b->poly[0].x0 = 0x9C;
            b->poly[0].y0 = 0x74;
            b->poly[0].x1 = 0xA4;
            b->poly[0].y1 = 0x74;
            b->poly[0].x2 = 0x9C;
            b->poly[0].y2 = 0x7C;
            b->poly[0].x3 = 0xA4;
            b->poly[0].y3 = 0x7C;
            b->poly[1] = b->poly[0];
            break;
        case 1:
            if (g_db_index == 0) {
                b->poly[g_db_index].r0 += -b->poly[g_db_index].r0 >> 2;
                b->poly[g_db_index].g0 += -b->poly[g_db_index].g0 >> 2;
                b->poly[g_db_index].b0 += -b->poly[g_db_index].b0 >> 2;
                b->speed += -b->speed >> 4;
                if ((b->speed >> 12) <= 0) {
                    b->state = 2;
                }
                ang = b->angle << 6;
                spd = b->speed >> 12;
                b->poly[g_db_index].x0 += spd * rsin(ang) / 4096;
                b->poly[g_db_index].y0 += spd * rcos(ang) / 4096;
                setXYWH(&b->poly[g_db_index], b->poly[g_db_index].x0, b->poly[g_db_index].y0, 8, 8);
            } else {
                b->poly[g_db_index].r0 = b->poly[g_db_index - 1].r0;
                b->poly[g_db_index].g0 = b->poly[g_db_index - 1].g0;
                b->poly[g_db_index].b0 = b->poly[g_db_index - 1].b0;
                setXYWH(&b->poly[g_db_index], b->poly[g_db_index - 1].x0, b->poly[g_db_index - 1].y0, 8, 8);
            }
            Ot_AddPrim(&g_db->ot[5], &b->poly[g_db_index]);
            break;
        case 2:
            break;
        }
    }
    Ot_AddPrim(&g_db->ot[5], &work->tpage[g_db_index]);
}
