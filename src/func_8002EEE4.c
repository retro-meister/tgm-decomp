#include "game.h"

extern char D_8006EE9C[];
extern char D_8006EEBC[];
void func_8004AD28(s32 x, s32 y, char *str, s32 arg3);

void func_8002EEE4(void) {
    s32 i;

    func_8004AD28(0x68, 0x70, D_8006EE9C, 0);
    func_8004AD28(0x130, 0x80, D_8006EEBC, 0);
    if (++D_801711D4->state[3] > 0x40) {
        D_801711D4->state[0]--;
        for (i = 1; i < 7; i++) {
            D_801711D4->state[i] = 0;
        }
    }
}
