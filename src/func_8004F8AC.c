#include "game.h"

typedef struct {
    s16 px;
    s16 py;
    s16 cx;
    s16 cy;
} TimPos;

extern char D_800704F4[];

s32 func_8003F4F4(void *dst, void *name);
void func_80029D44(u32 *addr, TimPos *pos);
void func_8004F90C(void);

s32 func_8004F8AC(void) {
    TimPos pos;
    func_8003F4F4((void *)0x801C9000, D_800704F4);
    pos.px = 0x2C0;
    pos.py = 0x100;
    pos.cx = 0;
    pos.cy = 0x1E4;
    func_80029D44((u32 *)0x801C9000, &pos);
    func_8004F90C();
    return 1;
}
