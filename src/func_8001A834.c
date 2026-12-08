#include "game.h"

typedef struct {
    u8 pad_00[0x38];
    s16 unk_38;
    u8 pad_3A[0x1A];
    u32 unk_54;
    u8 pad_58[0x42];
    u16 unk_9A;
    u8 pad_9C[0x2E4];
    u32 unk_380;
    s32 unk_384;
} Player;

extern u8 D_80073D38[10][19];

s32 func_80055F1C(void);

void func_8001A834(Player *p) {
    s32 tries;
    s32 level;
    s32 sum;
    s32 r;
    s32 i;
    s32 piece;

    tries = 0;
    p->unk_38 = 0;
    p->unk_9A = (p->unk_9A | 0x100) & 0x7FF;
    do {
        level = 9;
        if (p->unk_54 < 18000) {
            level = p->unk_54 / 1800;
        }
        sum = 0;
        r = func_80055F1C() % 180;
        i = 0;
        while (1) {
            sum += D_80073D38[level][i];
            if (sum >= r) {
                break;
            }
            i++;
            if (i >= 18) {
                i = 17;
                break;
            }
        }
        piece = i;
        if (p->unk_380 & (1 << piece)) {
            p->unk_380 &= ~(1 << piece);
            break;
        }
        tries++;
    } while (tries < 10000);
    p->unk_9A |= (piece + 1) << 11;
    p->unk_384++;
    if (p->unk_384 == 10) {
        p->unk_384 = 0;
        p->unk_380 = 0xFFFFF;
    }
}
