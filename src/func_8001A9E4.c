#include "common.h"

typedef struct {
    u8 pad_00[0x30];
    u32 flags;
    u8 pad_34[0x574];
} PlayerState;

extern PlayerState D_80176938[2];
extern u8 D_80172300;
extern void (*D_800721F8[])(void);
extern u16 D_80179474;
extern u32 D_801C005C;
extern s32 D_801C1208;

void func_8001AAE8(void);
void func_8004F724(s32 arg0);
void func_80059000(s32 arg0);
s32 func_80055F1C(void);
void func_80051620(void);

void func_8001A9E4(void) {
    PlayerState *p1;
    PlayerState *p2;

    func_8001AAE8();
    func_8004F724(1);
    func_80059000(1);
    while (1) {
        func_8004F724(1);
        D_80179474 = (u16)(D_80179474 + 1) + func_80055F1C();
        D_801C1208 = D_801C005C;
        p1 = &D_80176938[0];
        p2 = &D_80176938[1];
        if (!(p1->flags & 1) && !(p2->flags & 1)) {
            D_801C1208 = D_801C005C &= ~2;
        }
        func_80051620();
        D_800721F8[D_80172300]();
    }
}
