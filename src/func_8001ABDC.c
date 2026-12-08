#include "common.h"

extern void (*D_800721FC[])(void);
extern u8 D_80172301;

void func_8001ABDC(void) {
    D_800721FC[D_80172301]();
}
