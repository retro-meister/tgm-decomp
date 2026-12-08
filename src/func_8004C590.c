#include "game.h"

typedef struct {
    u8 pad_000[0x64];
    u16 unk_64;
    u8 pad_066[0x5A8 - 0x66];
} Player;

extern Player D_80176938[2];
extern u8 D_800704B0[];
extern s32 D_80074914[];

void func_800581A4(void *arg0, s32 arg1, s32 arg2);
void func_80057DE4(s32 arg0);

void func_8004C590(void) {
    s32 sel[2];
    s32 i;

    for (i = 0; i < 2; i++) {
        sel[i] = D_80176938[i].unk_64;
        sel[i] = (sel[i] < 0) ? 0 : (sel[i] > 18) ? 18 : sel[i];
    }
    func_800581A4(D_800704B0, D_80074914[sel[0]], D_80074914[sel[1]]);
    func_80057DE4(-1);
}
