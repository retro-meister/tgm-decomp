#include "game.h"

extern char D_800741B4[];
extern u8 D_801C007A;

void func_80059098(s32 mode);
char *func_80055F5C(char *dst, char *src);
s32 func_8003F5AC(char *name);
s32 func_8003F7C8(void *dst);
void func_8003F8E8(void);

s32 func_8003F4F4(void *dst, char *name) {
    s32 ret;

    func_80059098(0);
    strcpy((char *)0x1F800000, D_800741B4);
    func_80055F5C((char *)0x1F800000, name);
    if (func_8003F5AC(name) == -1) {
        func_8003F8E8();
        return -1;
    }
    ret = func_8003F7C8(dst);
    func_8003F8E8();
    if (D_801C007A == 0) {
        ((void (*)(void *, char *))0x1FB80000)(dst, name);
    }
    return ret;
}
