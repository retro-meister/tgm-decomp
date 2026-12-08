#include "game.h"

typedef struct {
    u8 pad_00[0x3A];
    s16 repeat;
} RepeatState;

extern u16 D_801C2120[2];
extern u16 D_801C2128[2];

s32 func_8001965C(RepeatState *s, s32 pad) {
    s32 result = 0;

    if (D_801C2128[pad] & 0x2000) {
        if (D_801C2120[pad] & 0x2000) {
            s->repeat = 0;
            result = 0x2000;
        } else if (s->repeat < 14) {
            s->repeat++;
        } else {
            result = 0x2000;
        }
    }
    if (D_801C2128[pad] & 0x8000) {
        if (D_801C2120[pad] & 0x8000) {
            s->repeat = 0;
            result = 0x8000;
        } else if (s->repeat < 14) {
            s->repeat++;
        } else {
            result = 0x8000;
        }
    }
    return result;
}
