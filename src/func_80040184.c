#include "game.h"

s32 func_800401FC(s16 *arg0);
s32 func_80040304(s16 *arg0);

void func_80040184(s16 *state) {
    switch (*state) {
    case 0:
        break;
    case 1:
        if (func_800401FC(state)) {
            *state = 0;
        } else {
            *state = 2;
        }
        break;
    case 2:
        if (func_80040304(state) == 0) {
            *state = 3;
        }
        break;
    }
}
