#include "game.h"

void func_80043618(void);

void func_80042ED0(void) {
    if (D_801C0068.region == 1 || D_801C0068.region == 3) {
        D_801859F0 = 0xE9;
    } else {
        D_801859F0 = 0xE0;
    }
    D_801C1204 = 0;
    func_80043618();
}
