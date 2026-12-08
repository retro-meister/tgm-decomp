#include "game.h"

typedef struct {
    s16 unk_0;
    s16 pad[6];
} Unk8013C728;

extern Unk8013C728 D_8013C728[2];

void func_8003F23C(void) {
    s32 i;
    s16 v = -1;

    for (i = 1; i >= 0; i--) {
        D_8013C728[i].unk_0 = v;
    }
}
