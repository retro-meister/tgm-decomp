#include "game.h"
#include "gtemac.h"

typedef struct {
    u8 pad_00[0x180];
    TILE tile[2];
} Unk8004EAC8Work;

typedef struct {
    u8 pad_00[0x0C];
    Unk8004EAC8Work work;
    u8 pad_1AC[0x260];
    PlayerState *player;
} Unk8004EAC8Task;

extern u8 *D_80179768;

void func_80015BCC(PlayerState *p);
void func_8005018C(u8 *ot, void *prim);
void func_80060C3C(PlayerState *p);
void func_80060CCC(PlayerState *p);

void func_8004EAC8(Unk8004EAC8Task *task) {
    PlayerState *other;
    Unk8004EAC8Work *work;
    SVECTOR *v;

    other = task->player->other;
    work = &task->work;
    func_80015BCC(other);
    func_80060C3C(other);
    func_80060CCC(other);

    v = (SVECTOR *)0x1F800000;
    v[0].vx = -28;
    v[0].vy = 140;
    v[0].vz = 0;
    v[1].vx = 28;
    v[1].vy = 84;
    v[1].vz = 0;

    gte_ldv0(&v[0]);
    gte_rtps();
    gte_ldv0(&v[1]);
    gte_stsxy(&work->tile[D_80179770].x0);
    gte_rtps();
    gte_stsxy(&v[0]);

    work->tile[D_80179770].w = v[0].vx - work->tile[D_80179770].x0;
    work->tile[D_80179770].h = v[0].vy - work->tile[D_80179770].y0;
    func_8005018C(D_80179768 + 0x84, &work->tile[D_80179770]);
}
