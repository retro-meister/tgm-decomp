#include "game.h"

typedef struct {
    u8 pad_00[4];
    MATRIX mtx;
    s16 angle;
    u8 pad_26[2];
    s32 pos[3];
    s32 vel[3];
} Debris;

typedef struct {
    u8 pad_00[3];
    u8 unk_03;
    u8 state;
    u8 pad_05[0xB3];
    Debris debris;
    u8 obj[1];
} DebrisTask;

extern u8 *D_80179768;
extern s32 D_80179770;

void func_80031010(MATRIX *m);
void func_80031210(s32 x, s32 y, s32 z);
void func_800313D8(s32 angle, u8 axis);
void func_80060C3C(MATRIX *m);
void func_80060CCC(MATRIX *m);
void func_80050BD0(void *obj, void *ot, s32 idx);

void func_80032328(DebrisTask *t) {
    Debris *d = &t->debris;
    s32 n = 14;

    if (t->unk_03 != 0) {
        n = 28;
    }
    if ((s16)(d->pos[1] >> 16) <= -n * 6) {
        t->state++;
        return;
    }
    func_80031010(&d->mtx);
    func_80031210((s16)(d->pos[0] >> 16), (s16)(d->pos[1] >> 16), (s16)(d->pos[2] >> 16));
    func_800313D8(d->angle, 'x');
    func_80060C3C(D_801C1218);
    func_80060CCC(D_801C1218);
    func_80050BD0(t->obj, D_80179768 + 0x70, D_80179770);
    if (!(D_801C1208 & 3)) {
        d->angle -= 500;
        d->pos[0] += d->vel[0];
        d->pos[1] += d->vel[1];
        d->pos[2] += d->vel[2];
        d->vel[1] -= 0x6000;
    }
}
