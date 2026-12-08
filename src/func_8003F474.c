#include "game.h"

typedef struct {
    s16 timer;
    s16 x;
    s16 y;
    s16 period;
    s16 unk_08;
    s16 unk_0A;
    s16 unk_0C;
} Flash;

extern Flash D_8013C728[2];

void func_8003F474(s16 x, s16 y, s16 count, s16 period, s16 arg4, s16 arg5) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (D_8013C728[i].timer < 0) {
            D_8013C728[i].x = x;
            D_8013C728[i].y = y;
            D_8013C728[i].timer = (count - 1) * period;
            D_8013C728[i].period = period;
            D_8013C728[i].unk_08 = arg4;
            D_8013C728[i].unk_0A = 100;
            D_8013C728[i].unk_0C = arg5;
            return;
        }
    }
}
