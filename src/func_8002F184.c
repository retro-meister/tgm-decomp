#include "game.h"

void func_8005186C(void);
void func_8002F218(void);
void func_8002F408(void);

void func_8002F184(void) {
    for (;;) {
        while (D_801C1208 & 0x40) {
            func_8005186C();
        }
        func_8002F218();
        for (;;) {
            do {
                func_8005186C();
            } while (D_801C1208 & 1);
            if (D_801C1208 & 0x40) {
                break;
            }
            func_8002F408();
        }
    }
}
