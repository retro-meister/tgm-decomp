#include "common.h"

extern s16 D_801795AC;
extern s32 **D_80176890;

s32 *func_8004FDF4(void) {
    if (D_801795AC > 0) {
        D_801795AC--;
        return *D_80176890++;
    }
    return NULL;
}
