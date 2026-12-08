#include "common.h"

extern s32 D_800747F8;

s32 func_800469F0(s32 value) {
    if (value != -1) {
        D_800747F8 = value;
    }
    return D_800747F8;
}
