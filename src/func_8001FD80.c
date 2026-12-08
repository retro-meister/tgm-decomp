#include "game.h"

void func_8001FAF0(void);
void func_8001FBC4(void);
void func_8001FC98(void);

void func_8001FD80(void) {
    switch (D_801C0068.region) {
    case 4:
        func_8001FAF0();
        break;
    case 5:
        func_8001FBC4();
        break;
    case 3:
    default:
        func_8001FC98();
        break;
    }
}
