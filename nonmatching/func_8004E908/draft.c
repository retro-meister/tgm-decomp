#include "game.h"
#include "gtemac.h"

typedef struct {
    s16 unk_00;
    s16 x;
    s16 unk_04;
    s16 y;
    u8 pad_08[8];
} Unk8004E908Item;

typedef struct {
    Unk8004E908Item items[4];
    POLY_FT4 poly[4][2];
} Unk8004E908Work;

typedef struct {
    u8 pad_00[0x0C];
    Unk8004E908Work work;
    u8 pad_18C[0x280];
    PlayerState *player;
} Unk8004E908Task;

extern u32 *D_80179768;

void func_80015BCC(PlayerState *p);
void func_8005018C(u32 *ot, void *prim);
void func_80060C3C(PlayerState *p);
void func_80060CCC(PlayerState *p);

void func_8004E908(Unk8004E908Task *task) {
    PlayerState *other;
    Unk8004E908Work *work;
    SVECTOR *v;
    s32 i;
    s16 x;
    s16 y;

    other = task->player->other;
    work = &task->work;
    func_80015BCC(other);
    func_80060C3C(other);
    func_80060CCC(other);

    v = (SVECTOR *)0x1F800000;
    for (i = 0; i < 4; i++) {
        x = (work->items[i].x - 6) * 14;
        y = work->items[i].y * 14;
        v[0].vz = 0;
        v[1].vz = 0;
        v[2].vz = 0;
        v[3].vz = 0;
        v[0].vx = x;
        v[0].vy = y;
        v[1].vx = x + 14;
        v[1].vy = y;
        v[2].vx = x;
        v[2].vy = y + 14;
        v[3].vx = x + 14;
        v[3].vy = y + 14;

        gte_ldv3(&v[0], &v[1], &v[2]);
        gte_rtpt();
        gte_ldv0(&v[3]);
        gte_stsxy3_ft4(&work->poly[i][D_80179770]);
        gte_rtps();
        gte_stsxy(&work->poly[i][D_80179770].x3);

        func_8005018C(&D_80179768[0x21], &work->poly[i][D_80179770]);
    }
}
