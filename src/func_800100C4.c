#include "common.h"

typedef struct Player {
    u8 pad_00[0x20];
    struct Player *other;
    s32 unk_24;
    u8 pad_28[0x08];
    u32 flags;
    u8 unk_34;
    u8 pad_35[0x43];
    s16 unk_78[4];
    s16 unk_80[4];
    s16 unk_88[4];
    s16 unk_90[4];
    u8 pad_98[0x24];
    s16 field[22][12];
    u8 pad_2CC[0x2DC];
} Player;

extern u8 D_80176930;
extern Player D_80176938[2];
extern u8 D_80179764[2];

void func_8001026C(Player *p);
s32 func_80055F1C(void);

void func_800100C4(void) {
    Player *p;
    s32 i;
    s32 j;
    s32 n;

    D_80176930 = 0;
    for (n = 0; n < 2; n++) {
        p = &D_80176938[n];
        p->other = &D_80176938[1 - n];
        p->unk_34 = n;
        p->unk_24 = 0;
        func_8001026C(p);
        p->unk_78[0] = p->unk_78[1] = p->unk_78[2] = 0;
        p->unk_80[0] = p->unk_80[1] = p->unk_80[2] = 0;
        p->unk_88[0] = p->unk_88[1] = p->unk_88[2] = 0;
        p->unk_90[0] = p->unk_90[1] = p->unk_90[2] = 0;
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 12; j++) {
                if (i == 0 || i == 21 || j == 0 || j == 11) {
                    p->field[i][j] = 1;
                } else if ((i + j) & 1) {
                    p->field[i][j] = 0;
                } else {
                    p->field[i][j] = func_80055F1C() % 7 + 2;
                }
            }
        }
        D_80179764[n] = 60;
        p->flags = 0x10;
    }
}
