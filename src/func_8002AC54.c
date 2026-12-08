#include "game.h"

void func_8002ACF4(void);
void func_8002AEF8(void);
void func_8004F724(s32 arg0);

void func_8002AC54(void) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        D_801711D4->state[i] = 0;
    }
    while (1) {
        switch (D_801711D4->state[7]) {
        case 0:
            func_8002ACF4();
            break;
        case 1:
            func_8002AEF8();
            break;
        }
        func_8004F724(1);
    }
}
