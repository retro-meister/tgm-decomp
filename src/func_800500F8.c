#include "game.h"

void func_8005186C(void);

void func_800500F8(void) {
    s32 buf[10];

    do {
        if (!(D_801C1208 & 0x40)) {
            goto next;
        }
    loop:
        do {
            func_8005186C();
        } while (D_801C1208 & 0x40);
        for (;;) {
        next:
            do {
                func_8005186C();
            } while (D_801C1208 & 1);
            if (D_801C1208 & 0x40) {
                goto loop;
            }
        }
    } while (0);
}
