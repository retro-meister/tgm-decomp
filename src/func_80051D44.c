#include "game.h"

typedef struct {
    s16 px;
    s16 py;
    s16 cx;
    s16 cy;
} TimPos;

extern char *D_8007A0E4[3];
extern TimPos D_8007A0F0[3];

void func_80052F18(void);
s32 func_8003F4F4(void *dst, void *name);
void func_80029D44(u32 *addr, TimPos *pos);

void func_80051D44(void) {
    s32 i;

    func_80052F18();
    for (i = 0; i < 3;) {
        if (func_8003F4F4((void *)0x801C9000, D_8007A0E4[i]) >= 0) {
            func_80029D44((u32 *)0x801C9000, &D_8007A0F0[i]);
            i++;
        }
    }
}
