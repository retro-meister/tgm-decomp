#include "common.h"

typedef struct {
    u8 pad_00[0x13];
    u8 unk_13;
} Sub594;

typedef struct {
    u8 pad_00[0x34];
    u8 unk_34;
    u8 unk_35;
    u8 pad_36[0x02];
    s16 unk_38;
    u8 pad_3A[0x04];
    s16 unk_3E;
    u8 pad_40[0x0C];
    s32 unk_4C;
    s32 unk_50;
    s32 unk_54;
    s32 unk_58;
    u32 score;
    s16 unk_60;
    s16 unk_62;
    s16 grade;
    s16 unk_66;
    u8 unk_68;
    u8 pad_69[0x03];
    s32 unk_6C;
    s32 unk_70;
    s16 unk_74;
    s16 unk_76;
    s16 unk_78[4];
    s16 unk_80[4];
    s16 unk_88[4];
    s16 unk_90[4];
    s16 unk_98;
    s16 unk_9A;
    s16 unk_9C;
    u8 pad_9E[0x0A];
    s16 unk_A8;
    u8 unk_AA;
    u8 unk_AB;
    u8 pad_AC[0x10];
    s16 field[22][12];
    s16 unk_2CC[8][10];
    u8 pad_36C[0x1C];
    s32 unk_388;
    s32 unk_38C;
    s32 unk_390;
    u8 pad_394[0x200];
    Sub594 *unk_594;
    s32 unk_598;
    s32 unk_59C;
    s32 unk_5A0;
    s16 unk_5A4;
    s16 unk_5A6;
} Player;

extern u8 D_80124B60[];

s32 func_8002A544(s16 grade);

void func_80010630(Player *p) {
    s32 i;
    s32 j;

    D_80124B60[p->unk_34] = 0;
    p->grade = 0;
    p->score = 0;
    p->unk_60 = 0;
    p->unk_62 = 0;
    p->unk_76 = 0;
    p->unk_38 = 0;
    p->unk_66 = 0;
    p->unk_70 = func_8002A544(p->grade);
    p->unk_50 = 1;
    p->unk_5A4 = 100;
    p->unk_5A6 = 100;
    p->unk_9A &= ~0x100;
    p->unk_6C = 0;
    p->unk_74 = 0;
    p->unk_4C = 0;
    p->unk_54 = 0;
    p->unk_58 = 0;
    p->unk_68 = 0;
    p->unk_3E = 0;
    p->unk_A8 = 0;
    p->unk_AA = 0;
    p->unk_AB = 0;
    p->unk_98 = 0;
    p->unk_9C &= ~0x100;
    p->unk_594->unk_13 = 0;
    p->unk_388 = 0;
    p->unk_38C = 0;
    p->unk_390 = 0;
    p->unk_35 = 0;
    p->unk_598 = p->unk_59C = p->unk_5A0 = 0;
    p->unk_78[0] = p->unk_78[1] = p->unk_78[2] = 0;
    p->unk_80[0] = p->unk_80[1] = p->unk_80[2] = 0;
    p->unk_88[0] = p->unk_88[1] = p->unk_88[2] = 0;
    p->unk_90[0] = p->unk_90[1] = p->unk_90[2] = 0;
    for (i = 0; i < 22; i++) {
        for (j = 0; j < 12; j++) {
            if (i == 0 || j == 0 || j == 11) {
                p->field[i][j] = 1;
            } else {
                p->field[i][j] = 0;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        for (j = 9; j >= 0; j--) {
            p->unk_2CC[i][j] = 0;
        }
    }
}
