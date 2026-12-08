#include "common.h"

extern s32 D_800741B8[10];

s32 func_80040398(s32 arg0) {
    s32 i;

    if (arg0 >= 0) {
        if (arg0 < 10) {
            i = arg0;
        } else {
            i = 9;
        }
    } else {
        i = 0;
    }
    return D_800741B8[i];
}
