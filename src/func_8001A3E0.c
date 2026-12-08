#include "common.h"

typedef struct {
    u8 pad_00[0x30];
    u32 flags;
    u8 unk_34;
    u8 pad_35[0x73];
    u16 unk_A8;
    u8 pad_AA[0x12];
    s16 field[22][12];
} PlayerState;

void func_8003EEA8(s16 arg0);
void func_8003F028(s32 arg0, s32 arg1, s32 arg2);
void func_80065B80(s32 arg0, s16 arg1, s16 arg2);

void func_8001A3E0(PlayerState *p) {
    s32 count = 0;
    s32 x;
    s32 y;

    for (y = 16; y < 21; y++) {
        for (x = 1; x < 11; x++) {
            if (p->field[y][x] != 0) {
                count++;
            }
        }
    }
    if (count < 10) {
        p->unk_A8 = 0;
        func_8003EEA8(p->unk_34 + 6);
        p->flags &= ~0x4000;
    } else if (count != p->unk_A8) {
        p->unk_A8 = count;
        func_8003F028(0, 8, p->unk_34 + 6);
        func_80065B80(p->unk_34 + 6, count * 2, count * 2);
    }
}
