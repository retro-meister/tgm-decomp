#include "game.h"

typedef struct {
    s32 unk_00;
    u8 pad_04[0x08];
    u8 unk_0C;
} SceneState;

extern SceneState D_80172300;
extern u8 D_8017230C;
extern s32 D_800741F0;
extern s32 D_800741F4;
extern char *D_800741B8[];

void func_80040BBC(void *addr);
void func_800404B4(void);

s32 func_800403D0(s32 n) {
    s32 i;

    D_800741F0 = 0;
    D_800741F4 = 0;
    if (n != -1 && (n & 0x100)) {
        D_800741F4 = 1;
        n -= 0x100;
    }
    if (n < 0) {
        D_8017230C = 0;
    } else {
        D_8017230C = n;
    }
    if (n >= 10) {
        D_8017230C = 9;
    }
    for (i = 0; i < 10; i++) {
        if (func_8003F4F4((void *)0x801C9000, D_800741B8[D_80172300.unk_0C]) >= 0) {
            break;
        }
    }
    func_80040BBC((void *)0x801C9000);
    func_800404B4();
    return 1;
}
