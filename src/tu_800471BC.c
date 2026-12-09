#include "game.h"
#include "gtemac.h"

typedef struct {
    s16 cell[22][12];
} Field;
typedef struct {
    s16 count;
    Field field;
} SavedField;
typedef struct {
    u8 active;
    u8 type;
    s16 wait;
    s16 timer;
    u8 pad_06[2];
    u8 step;
    u8 pad_09[3];
    SavedField saved;
    u8 pad_21E[0x1EE];
    PlayerState *player;
} PlayerTask;
void func_80019FD0(PlayerState *p);
void func_8004EDBC(PlayerTask *task);
void func_80055EEC(void *dst, s32 val, s32 len);
typedef struct {
    SPRT sprt[2][3];
    DR_TPAGE tpage[2][3];
} SprtSet2x3;
extern SprtSet2x3 D_80185850[2];
u16 func_80051DCC(s32);
u16 func_80051E10(s32 arg0);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
typedef struct {
    SPRT sprt[2];
    DR_TPAGE tpage[2];
} SprtSet2;
typedef struct {
    SPRT sprt[2][6];
    DR_TPAGE tpage[2];
} SprtSet2x6;
extern SprtSet2 D_8013D9C8[2];
extern SprtSet2x6 D_8013DA48[2];
extern s16 D_8013DA38[2];
extern u8 *D_80179768;
void func_8005018C(u8 *, void *);
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
} LINE_F2;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    u32 pad;
} LINE_F3;
typedef struct {
    POLY_G4 bg[2];
    POLY_G4 bar[2];
    POLY_G4 back[2];
    POLY_G4 shade[2];
    LINE_F3 frame[2][2];
    LINE_F2 tick[2][3];
    SPRT icon[2][3];
    DR_TPAGE tpage0[2];
    DR_TPAGE tpage1[2];
    DR_TPAGE tpage2[2];
} Gauge;
typedef struct {
    u8 pad00[0xC];
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    u8 pad12[4];
} GaugeState;
typedef struct {
    u16 x;
    u16 pad02;
    u16 y;
    u16 pad06;
} GaugePos;
extern Gauge D_8013DC48[2];
extern GaugeState D_8013E158[2];
u16 func_8005863C(s32 tp, s32 abr, s32 x, s32 y);
void func_800588E4(POLY_G4 *p);
void func_8005881C(void *p, s32 abe);
void func_800589C0(LINE_F3 *p);
void func_80058934(SPRT *p);
u16 func_80051E48(s32 a, s32 b);
typedef struct {
    u8 pad_00[0x0C];
    s16 unk_0C;
    s16 unk_0E;
    s16 unk_10;
    u8 pad_12[0x04];
} Unk8013E158;
typedef struct {
    POLY_G4 poly0[2];
    POLY_G4 poly1[2];
    POLY_G4 poly2[2];
    u8 pad_D8[0x1B0];
} Unk8013DC48;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
} LINE_G2;
typedef struct {
    POLY_G4 bar[3][2];
    POLY_G4 frame[2];
    LINE_F3 l3[2][2];
    LINE_F2 l2[2][3];
    LINE_G2 lg[2][3];
    DR_TPAGE tp0[2];
    DR_TPAGE tp1[2];
    DR_TPAGE tp2[2];
} MeterPrims;
typedef struct {
    s16 state;
    s16 timer;
    s16 level;
    s16 unk6[6];
    s16 flag;
    s16 unk14;
} Meter;
typedef struct {
    u16 x;
    u16 unk2;
    u16 y;
    u16 unk6;
} MeterPos;
typedef struct {
    s16 mode;
    u8 pad_02[10];
    s16 dir[3];
} BgColorAnim;
typedef struct ItemNode {
    u8 unk_00;
    u8 unk_01;
    u8 pad_02[0x40A];
    PlayerState *player;
    u8 pad_410[0x04];
    struct ItemNode *next;
} ItemNode;
typedef struct {
    SPRT sprt[2][6];
    DR_TPAGE tpage[2];
} ItemQueuePrims;
#define SP_I (*(s32 *)0x1F800000)
#define SP_T (*(s32 *)0x1F800008)
#define SP_RECT ((RECT *)0x1F800010)
typedef struct {
    POLY_G4 g4[2][2];
    s32 frame;
    s16 x0;
    s16 x1;
} Wipe;
typedef struct {
    u8 active;
    u8 type;
    s16 timer;
    s16 count;
    u8 pad_06[2];
    u8 step;
    u8 pad_09[3];
    Wipe w;
    u8 pad_A4[0x368];
    PlayerState *player;
} PlayerTask_2;
typedef struct {
    u8 active;
    u8 type;
    s16 count;
    s16 timer;
    s16 wait;
    u8 step;
    u8 pad_09[0x403];
    PlayerState *player;
} PlayerTask_3;
void func_8003F028(s32 arg0, s32 arg1, s32 arg2);
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} Vec3;
typedef struct {
    u8 pad_000[0xAB];
    u8 unkAB;
    u8 pad_0AC[0x388 - 0xAC];
    Vec3 unk388;
} Obj;
void func_80060C3C(MATRIX *m);
void func_80060CCC(MATRIX *m);
typedef struct {
    u8 state;
    u8 pad_01[0x40B];
    PlayerState *player;
} PlayerTask_4;
void func_800477D0(void);
void func_800479A0(void);
void func_80047EF0(void);
void func_800484E8(void);
void func_800486F4(void);
void func_80048BA8(BgColorAnim *anim, POLY_G4 *poly, s16 idx, PlayerState *arg3);
void func_80048D40(s16 idx, POLY_G4 *p);
void func_80048DDC(void);
void func_80048ECC(s16 arg0);
void func_80049BEC(MATRIX *m, POLY_G4 *p);
s32 func_80049E64(PlayerTask_4 *task);
s32 func_80049EE4(PlayerState *p);
s32 func_80049F24(PlayerState *p);
s32 func_80049F64(u8 arg0);

u8 D_800747FC[4] = { 1, 3, 5, 0 };

u8 D_80074800[4] = { 1, 2, 3, 0 };

s32 D_80074804[2] = { 110, 202 };

s32 D_8007480C[2][2] = { { 224, 78 }, { 224, 70 } };

s32 D_8007481C[2] = { 77, 279 };

s32 D_80074824[][2] = {
    { 0, 0 },
    { 32, 0 },
    { 64, 0 },
    { 96, 0 },
    { 128, 0 },
    { 160, 0 },
    { 192, 0 },
    { 224, 0 },
    { 0, 18 },
    { 32, 18 },
    { 64, 18 },
    { 96, 18 },
    { 128, 18 },
    { 160, 18 },
    { 192, 18 },
    { 224, 18 },
    { 0, 36 },
    { 32, 36 },
    { 0, 0 },
};

s32 D_800748BC = 0;

GaugePos D_800748C0[] = { { 0x006E, 0, 0x008A, 0 }, { 0x00C8, 0, 0x008A, 0 } };

u8 D_800748D0[] = { 0, 0, 0, 0 };

s32 D_800748D4[2] = { 110, 180 };

u8 D_800748DC[] = { 4, 5, 6, 7, 8, 0x0F, 0, 0 };

u8 D_800748E4[] = { 1, 2, 3, 9, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0, 0, 0 };

void func_800471BC(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    SavedField *s = &task->saved;
    s32 i;
    s32 j;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        func_80019FD0(p);
        if (!(other->flags & 0x20) && p->unk_AB == 0 && func_80049EE4(other) == 0) {
            p->unk_AB = 9;
            other->flags |= 0x2008;
            task->wait = 50;
            task->step++;
        }
        break;
    case 2:
        task->wait = 0;
        s->count = 0;
        s->field = *(Field *)other->field;
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                s->field.cell[i][j] = other->field[i][j];
                if (other->field[i][j] & 0xF) {
                    s->count = i;
                }
            }
        }
        other->unk_88[2] = 0;
        task->step++;
        break;
    case 3:
        if ((p->flags & 0x10000000) || (other->flags & 0x10000000)) {
            other->unk_90[1] = -0x9A;
            other->unk_80[1] = 0x9A;
            other->unk_88[2] += 0x40;
            if (other->unk_88[2] >= 0x800) {
                task->timer = 20;
                task->step++;
            }
        } else {
            other->unk_90[1] = 0x9A;
            other->unk_80[1] = -0x9A;
            other->unk_88[2] -= 0x40;
            if (other->unk_88[2] <= -0x800) {
                task->timer = 20;
                task->step++;
            }
        }
        break;
    case 4:
        if (--task->timer == 0) {
            task->timer = 4;
            task->step++;
        }
        break;
    case 5:
        other->unk_80[1] -= 8;
        if (--task->timer == 0) {
            task->timer = 2;
            task->step++;
        }
        break;
    case 6:
        other->unk_80[1] += 16;
        if (--task->timer == 0) {
            task->step++;
        }
        break;
    case 7:
        func_8003F028(0, 3, -1);
        if (s->count <= 0) {
            task->wait = 50;
            task->step = 10;
            break;
        }
        func_80055EEC(other->field, 0, sizeof(Field));
        for (i = 20; i > 0; i--) {
            for (j = 1; j < 11; j++) {
                other->field[i][j] = s->field.cell[s->count][j];
            }
            if (--s->count <= 0) {
                break;
            }
        }
        task->timer = 20;
        task->step++;
        break;
    case 8:
        if (--task->timer == 0) {
            task->step++;
        }
        break;
    case 9:
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                s->field.cell[i][j] = 0;
            }
        }
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                s->field.cell[i][j] = other->field[21 - i][11 - j];
            }
        }
        for (j = 1; j < 11; j++) {
            s->field.cell[21][j] = 0;
        }
        *(Field *)other->field = s->field;
        for (i = 0; i < 3; i++) {
            other->unk_88[i] = 0;
            other->unk_78[i] = 0;
            other->unk_90[i] = 0;
            other->unk_80[i] = 0;
        }
        task->wait = 50;
        task->step++;
        break;
    case 1:
    case 10:
        if (--task->wait == 0) {
            task->step++;
        }
        break;
    case 11:
        p->unk_AB = 0;
        for (i = 0; i < 3; i++) {
            other->unk_88[i] = 0;
            other->unk_78[i] = 0;
            other->unk_90[i] = 0;
            other->unk_80[i] = 0;
        }
        other->flags &= ~8;
        other->flags &= ~0x2000;
        func_8004EDBC(task);
        break;
    }
}

void func_800477A0(void) {
    func_800477D0();
    func_800479A0();
    func_80047EF0();
}

void func_800477D0(void) {
    s16 i;
    s16 j;
    s16 k;
    s16 y;
    SprtSet2x3 *p;
    SPRT *s;

    for (i = 0; i < 2; i++) {
        p = &D_80185850[i];
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 3; k++) {
                func_80058A40(&p->tpage[j][k], 1, 0, func_80051DCC(2) & 0xFFFF);
                s = &p->sprt[j][k];
                func_80058934(s);
                p->sprt[j][k].clut = func_80051E10(2);
                y = k * 10 + 0x20;
                s->x0 = D_80074804[j];
                s->y0 = y;
                s->r0 = 0x80;
                s->g0 = 0x80;
                s->b0 = 0x80;
                s->u0 = D_8007480C[0][0];
                s->v0 = D_8007480C[0][1];
                s->w = 8;
                s->h = 8;
            }
        }
    }
}

void func_800479A0(void) {
    s16 i;
    s16 j;
    s16 k;
    SprtSet2 *p2;
    SprtSet2x6 *p6;
    SPRT *s;

    for (i = 0; i < 2; i++) {
        p2 = &D_8013D9C8[i];
        for (j = 0; j < 2; j++) {
            func_80058A40(&p2->tpage[j], 1, 0, func_80051DCC(2) & 0xFFFF);
            s = &p2->sprt[j];
            func_80058934(s);
            s->clut = func_80051E10(2);
            s->x0 = D_8007481C[j];
            s->y0 = 0xD;
            s->r0 = 0x80;
            s->g0 = 0x80;
            s->b0 = 0x80;
            s->w = 0x20;
            s->h = 0x12;
        }
    }
    func_80048ECC(-1);
    for (i = 0; i < 2; i++) {
        p6 = &D_8013DA48[i];
        for (j = 0; j < 2; j++) {
            func_80058A40(&p6->tpage[j], 1, 0, func_80051DCC(2) & 0xFFFF);
            for (k = 0; k < 6; k++) {
                func_80058934(&p6->sprt[j][k]);
                s = &p6->sprt[j][k];
                s->clut = func_80051E10(2);
                s->x0 = 0;
                s->y0 = 0;
                s->r0 = 0x80;
                s->g0 = 0x80;
                s->b0 = 0x80;
                s->w = 0x20;
                s->h = 0x12;
            }
        }
    }
}

void func_80047BE4(void) {
    s16 i;
    s16 j;
    s16 n;
    s32 x;
    s32 y;
    u16 v;
    s16 cnt;
    s32 buf[16];
    u8 *ot;
    SprtSet2x3 *p;

    ot = D_80179768 + 0x200;
    p = &D_80185850[D_80179770];
    n = func_800491D0();
    for (i = 0; i < 2; i++) {
        cnt = D_80172300.wins[i];
        for (j = 0; j < n; j++) {
            x = i;
            y = j;
            if (y < cnt) {
                p->sprt[x][y].clut = 0x43E;
                setUV0(&p->sprt[x][y], D_8007480C[1][0], D_8007480C[1][1]);
                setRGB0(&p->sprt[x][y], 0xA0, 0x80, 0x80);
                func_8005018C(ot, &p->sprt[x][y]);
                func_8005018C(ot, &p->tpage[x][y]);
            } else {
                p->sprt[x][y].clut = func_80051E10(2);
                setRGB0(&p->sprt[x][y], 0x80, 0x80, 0x80);
                func_8005018C(ot, &p->sprt[x][y]);
                func_8005018C(ot, &p->tpage[x][y]);
            }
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

void func_80047EF0(void) {
    s16 j, i;
    Gauge *g;
    POLY_G4 *pg;
    LINE_F3 *lf;
    LINE_F2 *ln;
    SPRT *sp;
    s16 y, x;

    func_80055EEC(D_8013DC48, 0, sizeof(D_8013DC48));
    func_80055EEC(D_8013E158, 0, sizeof(D_8013E158));
    for (i = 0; i < 2; i++) {
        g = &D_8013DC48[i];
        D_8013E158[i].unk0C = D_8013E158[i].unk0E = D_8013E158[i].unk10 = -1;
        for (j = 0; j < 2; j++) {
            func_80058A40(&g->tpage1[j], 0, 1, func_8005863C(1, 1, 0, 0));
            func_80058A40(&g->tpage2[j], 0, 1, func_8005863C(0, 2, 0, 0));

            pg = &g->bg[j];
            func_800588E4(pg);
            pg->r0 = 0;
            pg->g0 = 0xFF;
            pg->b0 = 0;
            pg->r1 = 0;
            pg->g1 = 0xFF;
            pg->b1 = 0;
            pg->r2 = 0;
            pg->g2 = 0xA0;
            pg->b2 = 0;
            pg->r3 = 0;
            pg->g3 = 0xA0;
            pg->b3 = 0;

            pg = &g->bar[j];
            func_800588E4(pg);
            pg->r0 = 0xC8;
            pg->g0 = 0;
            pg->b0 = 0;
            pg->r1 = 0xC8;
            pg->g1 = 0;
            pg->b1 = 0;
            pg->r2 = 0xC8;
            pg->g2 = 0xC8;
            pg->b2 = 0;
            pg->r3 = 0xC8;
            pg->g3 = 0xC8;
            pg->b3 = 0;

            pg = &g->shade[j];
            func_800588E4(pg);
            func_8005881C(pg, 1);
            pg->r0 = 0x78;
            pg->g0 = 0x78;
            pg->b0 = 0x78;
            pg->r1 = 0x78;
            pg->g1 = 0x78;
            pg->b1 = 0x78;
            pg->r2 = 0x78;
            pg->g2 = 0x78;
            pg->b2 = 0x78;
            pg->r3 = 0x78;
            pg->g3 = 0x78;
            pg->b3 = 0x78;

            func_800588E4(&g->back[j]);

            lf = g->frame[j];
            x = D_800748C0[j].x;
            y = D_800748C0[j].y;
            func_800589C0(lf);
            lf->r0 = 0xC8;
            lf->g0 = 0xC8;
            lf->b0 = 0xC8;
            lf->x0 = x;
            lf->y0 = y;
            lf->x1 = x + 8;
            lf->y1 = y;
            lf->x2 = x + 8;
            lf->y2 = y + 0x3D;
            lf++;
            func_800589C0(lf);
            lf->r0 = 0xC8;
            lf->g0 = 0xC8;
            lf->b0 = 0xC8;
            lf->x0 = x;
            lf->y0 = y;
            lf->x1 = x;
            lf->y1 = y + 0x3D;
            lf->x2 = x + 8;
            lf->y2 = y + 0x3D;

            if (j == 0) {
                x = D_800748C0[0].x + 10;
            } else {
                x = D_800748C0[j].x - 5;
            }
            ln = &g->tick[j][0];
            y = D_800748C0[j].y;
            SetLineF2(ln);
            ln->r0 = 0xC8;
            ln->g0 = 0xC8;
            ln->b0 = 0xC8;
            ln->x0 = x;
            ln->y0 = y;
            ln->x1 = x + 3;
            ln->y1 = y;
            ln = &g->tick[j][1];
            SetLineF2(ln);
            y += 0x1F;
            ln->r0 = 0xC8;
            ln->g0 = 0xC8;
            ln->b0 = 0xC8;
            ln->x0 = x;
            ln->y0 = y;
            ln->x1 = x + 3;
            ln->y1 = y;
            ln = &g->tick[j][2];
            SetLineF2(ln);
            y += 0x1E;
            ln->r0 = 0xC8;
            ln->g0 = 0xC8;
            ln->b0 = 0xC8;
            ln->x0 = x;
            ln->y0 = y;
            ln->x1 = x + 3;
            ln->y1 = y;

            func_80058A40(&g->tpage0[j], 1, 0, func_80051DCC(0));

            sp = &g->icon[j][0];
            func_80058934(sp);
            sp->clut = func_80051E48(0, 0);
            sp->w = 0x14;
            sp->h = 0xE;
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            x = D_800748C0[j].x;
            y = D_800748C0[j].y;
            if (j == 0) {
                sp->x0 = x;
                sp->y0 = y - 0x12;
                sp->u0 = 0;
                sp->v0 = 0xDF;
            } else {
                sp->x0 = x - 10;
                sp->y0 = y - 0x12;
                sp->u0 = 0x18;
                sp->v0 = 0xDF;
            }

            sp = &g->icon[j][1];
            func_80058934(sp);
            sp->clut = func_80051E48(0, 0);
            sp->u0 = 0x38;
            sp->v0 = 0xDF;
            sp->w = 4;
            sp->h = 6;
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            if (j == 0) {
                sp->x0 = x + 0x10;
                sp->y0 = y;
            } else {
                sp->x0 = x - 0xB;
                sp->y0 = y;
            }

            sp = &g->icon[j][2];
            func_80058934(sp);
            sp->clut = func_80051E48(0, 0);
            sp->u0 = 0x30;
            sp->v0 = 0xDF;
            sp->w = 4;
            sp->h = 6;
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            if (j == 0) {
                sp->x0 = x + 0x10;
                sp->y0 = y + 0x38;
            } else {
                sp->x0 = x - 0xB;
                sp->y0 = y + 0x38;
            }
        }
    }
}

void func_800484E8(void) {
    s32 i;
    s32 j;
    POLY_G4 *p;
    Unk8013DC48 *s;

    func_80055EEC((*(Unk8013E158 (*)[2])&D_8013E158), 0, sizeof((*(Unk8013E158 (*)[2])&D_8013E158)));

    for (i = 0; i < 2; i++) {
        (*(Unk8013E158 (*)[2])&D_8013E158)[i].unk_10 = -1;
        (*(Unk8013E158 (*)[2])&D_8013E158)[i].unk_0E = -1;
        (*(Unk8013E158 (*)[2])&D_8013E158)[i].unk_0C = -1;

        s = &(*(Unk8013DC48 (*)[2])&D_8013DC48)[i];
        for (j = 0; j < 2; j++) {
            p = &s->poly0[j];
            p->r0 = 0;
            p->g0 = 255;
            p->b0 = 0;
            p->r1 = 0;
            p->g1 = 255;
            p->b1 = 0;
            p->r2 = 0;
            p->g2 = 160;
            p->b2 = 0;
            p->r3 = 0;
            p->g3 = 160;
            p->b3 = 0;
            p->x0 = 0;
            p->y0 = 0;
            p->x1 = 0;
            p->y1 = 0;
            p->x2 = 0;
            p->y2 = 0;
            p->x3 = 0;
            p->y3 = 0;

            p = &s->poly1[j];
            func_800588E4(p);
            p->r0 = 200;
            p->g0 = 0;
            p->b0 = 0;
            p->r1 = 200;
            p->g1 = 0;
            p->b1 = 0;
            p->r2 = 200;
            p->g2 = 200;
            p->b2 = 0;
            p->r3 = 200;
            p->g3 = 200;
            p->b3 = 0;
            p->x0 = 0;
            p->y0 = 0;
            p->x1 = 0;
            p->y1 = 0;
            p->x2 = 0;
            p->y2 = 0;
            p->x3 = 0;
            p->y3 = 0;

            p = &s->poly2[j];
            func_800588E4(p);
            p->r0 = 255;
            p->g0 = 0;
            p->b0 = 0;
            p->r1 = 255;
            p->g1 = 0;
            p->b1 = 0;
            p->r2 = 255;
            p->g2 = 255;
            p->b2 = 0;
            p->r3 = 255;
            p->g3 = 255;
            p->b3 = 0;
            p->x0 = 0;
            p->y0 = 0;
            p->x1 = 0;
            p->y1 = 0;
            p->x2 = 0;
            p->y2 = 0;
            p->x3 = 0;
            p->y3 = 0;
        }
    }
}

void func_800486F4(void) {
    s16 j;
    s16 i;
    s16 h;
    MeterPrims *p;
    u8 *ot;
    PlayerState *pl;
    Meter *m;
    POLY_G4 *poly;
    s16 lv;
    s32 x0, x1, y, y1;

    ot = D_80179768 + 0x204;
    p = &(*(MeterPrims (*)[2])&D_8013DC48)[D_80179770];
    for (i = 0; i < 2; i++) {
        pl = &D_80176938[i];
        m = &(*(Meter (*)[2])&D_8013E158)[i];
        if (D_800748BC != 0) {
            lv = m->level;
        } else {
            lv = m->level = pl->unk_38;
        }
        if (lv >= 2) {
            m->flag = 1;
        }
        for (;;) {
            switch (m->state) {
            case 0:
                h = lv * 3;
                if (m->flag == 1 && lv == 0) {
                    m->state = 1;
                    continue;
                }
                break;
            case 1:
                h = 60;
                if (m->flag == 1 && lv == 1) {
                    m->timer = 0;
                    m->state = 2;
                    continue;
                }
                break;
            case 2:
                h = 60;
                if (pl->unk_AB != 0 || (m->flag == 1 && lv != 1)) {
                    m->state = 0;
                    continue;
                }
                break;
            }
            break;
        }
        switch (m->state) {
        case 0:
            poly = &p->bar[0][i];
            break;
        case 1:
            poly = &p->bar[1][i];
            break;
        case 2:
            poly = &p->bar[2][i];
            break;
        }
        if (!(D_801C1208 & 3)) {
            func_80048BA8(m, poly, i, pl);
        }
        x0 = (*(MeterPos (*)[2])&D_800748C0)[i].x + 1;
        x1 = (*(MeterPos (*)[2])&D_800748C0)[i].x + 8;
        y = (*(MeterPos (*)[2])&D_800748C0)[i].y;
        y1 = y + 0x3D;
        poly->x0 = x0;
        poly->y0 = y - (s16)(h - 0x3D);
        poly->x1 = x1;
        poly->y1 = y - (s16)(h - 0x3D);
        poly->x2 = x0;
        poly->y2 = y1;
        poly->x3 = x1;
        poly->y3 = y1;
        func_8005018C(ot, poly);
        func_8005018C(ot, &p->tp1[i]);
        func_8005018C(ot, &p->l3[i][0]);
        func_8005018C(ot, &p->l3[i][1]);
        poly = &p->frame[i];
        poly->x0 = x0;
        poly->y0 = y + 1;
        poly->x1 = x1;
        poly->y1 = y + 1;
        poly->x2 = x0;
        poly->y2 = y1;
        poly->x3 = x1;
        poly->y3 = y1;
        func_8005018C(ot + 4, poly);
        func_8005018C(ot + 4, &p->tp2[i]);
        func_8005018C(ot, &p->l2[i][0]);
        func_8005018C(ot, &p->l2[i][1]);
        func_8005018C(ot, &p->l2[i][2]);
        for (j = 0; j < 3; j++) {
            func_8005018C(ot, &p->lg[i][j]);
        }
        func_8005018C(ot, &p->tp0[i]);
    }
}

void func_80048BA8(BgColorAnim *anim, POLY_G4 *poly, s16 idx, PlayerState *arg3) {
    s32 dir;
    s32 next;
    s32 step;

    dir = anim->dir[anim->mode];
    switch (anim->mode) {
    case 0:
        step = dir * 3;
        next = poly->g0 + step;
        if (dir == -1 && next < 0xB4) {
            dir = 1;
        }
        if (dir == 1 && next > 0xFF) {
            dir = -1;
        }
        step = dir * 3;
        poly->g0 += step;
        poly->g1 += step;
        poly->g2 += step;
        poly->g3 += step;
        break;
    case 1:
        next = poly->r0;
        step = dir * 10;
        next += step;
        if (dir == -1 && next < 0xA0) {
            dir = 1;
        }
        if (dir == 1 && next > 0xC8) {
            dir = -1;
        }
        step = dir * 10;
        poly->r0 += step;
        poly->r1 += step;
        poly->r2 += step;
        poly->r3 += step;
        poly->g2 += step;
        poly->g3 += step;
        break;
    case 2:
        func_80048D40(idx, poly);
        break;
    }
    anim->dir[anim->mode] = dir;
}

void func_80048D40(s16 idx, POLY_G4 *p) {
    if (D_800748D0[idx] ^= 1) {
        p->r0 = 0xFF;
        p->g0 = 0;
        p->b0 = 0;
        p->r1 = 0xFF;
        p->g1 = 0;
        p->b1 = 0;
        p->r2 = 0xFF;
        p->g2 = 0xFF;
        p->b2 = 0;
        p->r3 = 0xFF;
        p->g3 = 0xFF;
        p->b3 = 0;
    } else {
        p->r0 = 0;
        p->g0 = 0xFF;
        p->b0 = 0;
        p->r1 = 0;
        p->g1 = 0xFF;
        p->b1 = 0;
        p->r2 = 0xFF;
        p->g2 = 0xFF;
        p->b2 = 0xFF;
        p->r3 = 0xFF;
        p->g3 = 0xFF;
        p->b3 = 0xFF;
    }
}

void func_80048DDC(void) {
    s32 i;
    s16 val;
    u8 *ot;
    SprtPair *pair;

    ot = D_80179768 + 0x200;
    pair = &(*(SprtPair (*)[2])&D_8013D9C8)[D_80179770];
    for (i = 0; i < 2; i++) {
        val = D_8013DA38[i];
        if (val != 0) {
            pair->sprt[i].u0 = D_80074824[val - 1][0];
            pair->sprt[i].v0 = D_80074824[val - 1][1];
            func_8005018C(ot, &pair->sprt[i]);
            func_8005018C(ot, &pair->tpage[i]);
        }
    }
}

void func_80048ECC(s16 arg0) {
    if (arg0 == -1) {
        D_8013DA38[1] = 0;
        D_8013DA38[0] = 0;
    } else {
        D_8013DA38[arg0] = 0;
    }
}

void func_80048F08(ItemNode *node) {
    u8 cnt[2];
    u8 kind[2];
    u8 slot[2];
    u8 *ot;
    ItemQueuePrims *prims;
    u8 type;
    u8 i;
    u8 drawn;
    ItemNode *cur;
    u8 side;
    SPRT *s;
    PlayerState *p;
    s32 k;

    cnt[1] = 0;
    cnt[0] = 0;
    kind[1] = 0;
    kind[0] = 0;
    slot[1] = 0;
    slot[0] = 0;
    ot = D_80179768 + 0x188;
    prims = &(*(ItemQueuePrims (*)[2])&D_8013DA48)[D_80179770];
    type = side = func_80049F64(node->unk_01);
    if (type != 0) {
        drawn = 0;
        p = node->player;
        cnt[p->unk_34]++;
        kind[p->unk_34] = type;
        cur = node->next;
        for (i = 0; i < 5 && cur != NULL; i++) {
            node = cur;
            cur = cur->next;
            side = func_80049F64(node->unk_01);
            type = side;
            if (type != 0) {
                p = node->player;
                side = p->unk_34;
                cnt[p->unk_34]++;
                kind[p->unk_34] = type;
                side ^= type - 1;
                if (!(cnt[0] == 1 && cnt[1] == 1 && kind[0] == kind[1])) {
                    if (!(cnt[p->unk_34] == 1 && p->unk_AB == node->unk_01)) {
                        slot[side]++;
                        s = &prims->sprt[side][i];
                        k = node->unk_01;
                        if (k != 0) {
                            s->u0 = D_80074824[k - 1][0];
                            s->v0 = D_80074824[k - 1][1];
                            s->x0 = D_800748D4[side];
                            s->y0 = 0x64 - (slot[side] - 1) * 0x14;
                            func_8005018C(ot, s);
                            drawn = 1;
                        }
                    }
                }
            }
        }
        if (drawn != 0) {
            func_8005018C(ot, &prims->tpage[drawn]);
        }
    }
}

u8 func_800491AC(void) {
    return D_800747FC[D_801C1204 & 3];
}

u8 func_800491D0(void) {
    return D_80074800[D_801C1204 & 3];
}

void func_800491F4(PlayerTask_2 *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    Wipe *w = &task->w;
    s32 i;
    s32 k;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        func_80019FD0(p);
        if (!(other->flags & 0x20) && p->unk_AB == 0 && func_80049EE4(other) == 0 && func_80049F24(other) == 0) {
            p->unk_AB = 0x11;
            for (i = 0; i < 2; i++) {
                func_800588E4(&w->g4[0][i]);
                func_8005881C(&w->g4[0][i], 1);
                setRGB0(&w->g4[0][i], 0, 0, 0);
                setRGB1(&w->g4[0][i], 0xF0, 0xF0, 0xF0);
                setRGB2(&w->g4[0][i], 0, 0, 0);
                setRGB3(&w->g4[0][i], 0xF0, 0xF0, 0xF0);
                w->g4[1][i] = w->g4[0][i];
            }
            task->count = 1;
            w->x0 = -70;
            w->frame = 0;
            w->x1 = -56;
            other->flags |= 0x2000;
            p->flags |= 8;
            other->flags |= 8;
            p->flags |= 0x2000;
            task->timer = 50;
            task->step++;
        }
        break;
    case 1:
        if (--task->timer == 0) {
            task->step++;
            func_8003F028(0, 6, -1);
        }
        break;
    case 2:
        if (w->frame++ & 1) {
            for (SP_I = 1; SP_I < 21; SP_I++) {
                SP_T = other->field[SP_I][task->count];
                if (!(SP_T & 0x100)) {
                    other->field[SP_I][task->count] = p->field[SP_I][task->count];
                }
                p->field[SP_I][task->count] = SP_T & ~0x100;
            }
            task->count++;
        }
        SP_RECT[0].w = 10;
        SP_RECT[0].x = w->x0;
        SP_RECT[0].y = 0x126;
        SP_RECT[1].w = 10;
        SP_RECT[1].x = w->x1;
        SP_RECT[1].y = 0x126;
        SP_RECT[2].w = 10;
        SP_RECT[2].x = w->x0;
        SP_RECT[2].y = 0xE;
        SP_RECT[3].w = 10;
        SP_RECT[3].x = w->x1;
        SP_RECT[3].y = 0xE;
        SP_T = D_80179770;
        func_80049BEC(p, &w->g4[SP_T][0]);
        func_80049BEC(other, &w->g4[SP_T][1]);
        w->x0 += 7;
        w->x1 += 7;
        for (k = 1; k < 11; k++) {
            other->field[21][k] = 0;
            p->field[21][k] = 0;
        }
        if (task->count == 11) {
            task->timer = 50;
            task->step++;
        }
        break;
    case 3:
        if (--task->timer == 0) {
            p->flags &= ~8;
            other->flags &= ~8;
            other->flags &= ~0x2000;
            p->unk_AB = 0;
            func_8004EDBC(task);
        }
        break;
    }
}

void func_80049680(PlayerTask_3 *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    s32 i;
    s32 j;
    s32 found;
    s16 v;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        func_80019FD0(p);
        if (!(other->flags & 0x20) && p->unk_AB == 0 && func_80049EE4(other) == 0) {
            p->unk_AB = 2;
            other->flags |= 0x2008;
            task->count = 50;
            task->step++;
        }
        break;
    case 1:
        task->count--;
        if (task->count == 0) {
            task->step++;
        }
        break;
    case 2:
        task->count = 0;
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                if (other->field[i][j] & 0xF) {
                    task->count = i;
                }
            }
        }
        if (task->count <= 0) {
            other->flags &= ~8;
            p->unk_AB = 0;
            func_8004EDBC(task);
        } else {
            task->timer = 1;
            task->wait = 4;
            func_8003F028(0, 5, -1);
            task->step++;
        }
        break;
    case 3:
        if (task->timer > task->count) {
            task->timer = 1;
            task->wait = 4;
            func_8003F028(0, 5, -1);
            task->step++;
            break;
        }
        if (task->wait == 4) {
            for (j = 1; j < 11; j++) {
                v = other->field[task->timer][j];
                if (!(v & 0x100) && (v & 0xF)) {
                    other->field[task->timer][j] = 1;
                }
            }
        }
        for (j = 1; j < 11; j++) {
            other->field[21][j] = 0;
        }
        if (--task->wait == 0) {
            task->wait = 4;
            task->timer++;
            func_8003F028(0, 5, -1);
        }
        break;
    case 4:
        if (task->timer > task->count) {
            task->timer = 1;
            task->wait = 4;
            func_8003F028(0, 5, -1);
            task->step++;
            break;
        }
        if (task->wait == 4) {
            found = 0;
            for (j = 1; j < 11; j++) {
                if (other->field[task->timer][j] & 0xF) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                for (j = 1; j < 11; j++) {
                    v = other->field[task->timer][j];
                    if (!(v & 0x100)) {
                        if (v & 0xF) {
                            other->field[task->timer][j] = 0;
                        } else {
                            other->field[task->timer][j] = 1;
                        }
                    }
                }
            }
        }
        if (--task->wait == 0) {
            task->wait = 4;
            task->timer++;
            func_8003F028(0, 5, -1);
        }
        break;
    case 5:
        if (task->timer > task->count) {
            task->timer = 1;
            task->wait = 4;
            task->step++;
            func_8003F028(0, 5, -1);
            break;
        }
        if (task->wait == 4) {
            for (j = 1; j < 11; j++) {
                if ((other->field[task->timer][j] & 0xF) == 1) {
                    other->field[task->timer][j] = task->timer % 7 + 2;
                }
            }
        }
        if (--task->wait == 0) {
            task->wait = 4;
            task->timer++;
            func_8003F028(0, 5, -1);
        }
        break;
    case 6:
        task->count = 0;
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                if (!(other->field[i][j] & 0xF)) {
                    break;
                }
            }
            if (j >= 11) {
                task->count = 1;
                break;
            }
        }
        task->timer = 50;
        task->step++;
        break;
    case 7:
        task->timer--;
        if (task->timer == 0) {
            task->step++;
        }
        break;
    case 8:
        other->flags &= ~8;
        other->flags &= ~0x2000;
        if (task->count != 0) {
            other->unk_25 = 30;
        }
        task->step++;
        p->unk_AB = 0;
        func_8004EDBC(task);
        break;
    }
}

void func_80049BD4(Obj *obj) {
    Vec3 *v = &obj->unk388;
    v->a = 0;
    v->b = 0;
    v->c = 0;
    obj->unkAB = 0;
}

void func_80049BEC(MATRIX *m, POLY_G4 *p) {
    SVECTOR unused;

    func_80060C3C(m);
    func_80060CCC(m);

    gte_ldv0((SVECTOR *)0x1F800010);
    gte_rtps();
    gte_ldv0((SVECTOR *)0x1F800018);
    gte_stsxy(&p->x0);
    gte_stszotz((s32 *)0x1F800030);
    gte_rtps();
    gte_ldv0((SVECTOR *)0x1F800020);
    gte_stsxy(&p->x1);
    gte_rtps();
    gte_ldv0((SVECTOR *)0x1F800028);
    gte_stsxy(&p->x2);
    gte_rtps();
    gte_stsxy(&p->x3);
    gte_stszotz((s32 *)0x1F800030);

    *(s32 *)0x1F800030 = (*(s32 *)0x1F800030 << 1) >> 1;
    func_8005018C(&(*(u32 * *)&D_80179768)[(*(s32 *)0x1F800030 / 4) + 0x1C], p);
}

s32 func_80049D54(PlayerState *p) {
    s32 *sp = (s32 *)0x1F800000;
    s32 moved = 0;

    for (sp[0] = 1; sp[0] < 22; sp[0]++) {
        sp[1] = 1;
    loop_x:
        if (p->field[sp[0]][sp[1]] == 0) {
            sp[2] = sp[0] + 1;
        loop_y2:
            if (sp[2] < 22) {
                if (p->field[sp[2]][sp[1]] != 0) {
                    p->field[sp[0]][sp[1]] = p->field[sp[2]][sp[1]];
                    moved = 1;
                    p->field[sp[2]][sp[1]] = 0;
                } else {
                    sp[2]++;
                    goto loop_y2;
                }
            }
        }
        sp[1]++;
        if (sp[1] < 11) {
            goto loop_x;
        }
    }
    return moved;
}

s32 func_80049E64(PlayerTask_4 *task) {
    PlayerState *p = task->player;
    s32 i;

    if (D_801C1208 & 3) {
        return 1;
    }
    if (!(p->flags & 1) || (D_801C1208 & 0x40)) {
        for (i = 0; i < 3; i++) {
            p->unk_88[i] = 0;
            p->unk_78[i] = 0;
            p->unk_90[i] = 0;
            p->unk_80[i] = 0;
        }
        p->unk_AB = 0;
        func_8004EDBC(task);
        return 1;
    }
    return 0;
}

s32 func_80049EE4(PlayerState *p) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (D_800748DC[i] == p->unk_AB) {
            return 1;
        }
    }
    return 0;
}

s32 func_80049F24(PlayerState *p) {
    s32 i;

    for (i = 0; i < 13; i++) {
        if (D_800748E4[i] == p->unk_AB) {
            return 1;
        }
    }
    return 0;
}

s32 func_80049F64(u8 arg0) {
    s32 i;
    for (i = 0; i < 6; i++) {
        if (D_800748DC[i] == arg0) {
            return 1;
        }
    }
    for (i = 0; i < 13; i++) {
        if (D_800748E4[i] == arg0) {
            return 2;
        }
    }
    return 0;
}
