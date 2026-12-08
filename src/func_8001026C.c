#include "game.h"

typedef struct {
    u8 pad_00[0x13];
    u8 unk_13;
} Unk594;

typedef struct {
    u8 pad_00[0x20];
    void *other;
    u8 unk_24;
    u8 unk_25;
    u8 pad_26[0x02];
    s16 unk_28;
    s16 unk_2A;
    u8 pad_2C[0x04];
    u32 flags;
    u8 unk_34;
    u8 unk_35;
    u8 unk_36;
    u8 unk_37;
    s16 unk_38;
    u8 pad_3A[0x04];
    s16 unk_3E;
    s32 seed;
    u8 unk_44[4];
    u8 unk_48[4];
    s32 unk_4C;
    s32 unk_50;
    u32 unk_54;
    u32 unk_58;
    u32 score;
    s16 unk_60;
    u16 unk_62;
    u16 grade;
    u16 unk_66;
    u8 unk_68;
    u8 pad_69[0x03];
    s32 unk_6C;
    u32 unk_70;
    s16 unk_74;
    s16 unk_76;
    s16 unk_78[4];
    s16 unk_80[4];
    s16 unk_88[4];
    s16 unk_90[4];
    s16 unk_98;
    s16 unk_9A;
    s16 unk_9C;
    u16 unk_9E;
    u8 pad_A0[0x02];
    s16 unk_A2;
    u8 pad_A4[0x02];
    s16 unk_A6;
    u16 unk_A8;
    u8 unk_AA;
    u8 unk_AB;
    u8 pad_AC[0x10];
    s16 field[22][12];
    s16 unk_2CC[8][10];
    u8 pad_36C[0x14];
    u32 bag_mask;
    s32 bag_count;
    s32 unk_388;
    s32 unk_38C;
    s32 unk_390;
    u8 pad_394[0x200];
    Unk594 *unk_594;
    s32 unk_598;
    s32 unk_59C;
    s32 unk_5A0;
    s16 unk_5A4;
    s16 unk_5A6;
} Player;

extern u8 D_8012B030[];

s32 func_8002A544(s16 grade);
void func_80048ECC(u8 arg0);

void func_8001026C(Player *p) {
    s32 i;
    s32 j;

    D_80124B60[p->unk_34] = 0;
    p->grade = 0;
    p->score = 0;
    p->unk_60 = 0;
    p->unk_62 = 0;
    p->unk_76 = 0;
    p->unk_66 = 0;
    p->unk_68 = 0;
    p->unk_70 = func_8002A544(p->grade);
    p->unk_50 = 1;
    p->unk_5A4 = 100;
    p->unk_5A6 = 100;
    p->bag_mask = 0xFFFFF;
    p->unk_9A &= ~0x100;
    p->unk_6C = 0;
    p->unk_74 = 0;
    p->unk_4C = 0;
    p->unk_54 = 0;
    p->unk_58 = 0;
    p->unk_3E = 0;
    p->unk_A8 = 0;
    p->unk_AA = 0;
    p->unk_98 = 0;
    p->unk_AB = 0;
    p->unk_38 = 0;
    p->unk_9C &= ~0x100;
    p->unk_594->unk_13 = 0;
    p->seed = D_80179474;
    i = (u16)rng_step(&p->seed, 1) % 7;
    j = 1;
    if (i == 1 || i == 2 || i == 5) {
        do {
            i = (u16)rng_step(&p->seed, 1) % 7;
            if (i != 1 && i != 2 && i != 5) {
                j = 0;
            }
        } while (j);
    }
    p->unk_9A = i + 2;
    p->unk_44[3] = 1;
    p->unk_44[2] = 1;
    p->unk_44[1] = 1;
    p->unk_44[0] = 1;
    p->unk_48[3] = 2;
    p->unk_48[2] = 2;
    p->unk_48[1] = 2;
    p->unk_48[0] = 2;
    p->unk_44[0] = p->unk_9A - 2;
    p->unk_388 = 0;
    p->unk_38C = 0;
    p->unk_390 = 0;
    p->unk_35 = 0;
    D_8012B030[p->unk_34] = 0;
    p->unk_5A0 = 0;
    p->unk_59C = 0;
    p->unk_598 = 0;
    func_80048ECC(p->unk_34);
    p->unk_78[2] = 0;
    p->unk_78[1] = 0;
    p->unk_78[0] = 0;
    p->unk_80[2] = 0;
    p->unk_80[1] = 0;
    p->unk_80[0] = 0;
    p->unk_88[2] = 0;
    p->unk_88[1] = 0;
    p->unk_88[0] = 0;
    p->unk_90[2] = 0;
    p->unk_90[1] = 0;
    p->unk_90[0] = 0;
    for (i = 0; i < 22; i++) {
        for (j = 0; j < 12; j++) {
            if (i == 0 || j == 0 || j == 11) {
                p->field[i][j] = 1;
            } else {
                p->field[i][j] = 0;
            }
        }
    }
    for (i = 0; i < 12; i++) {
        p->field[0][i] = 0x60;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 10; j++) {
            p->unk_2CC[i][j] = 0;
        }
    }
    p->flags &= ~0x10;
    p->flags &= ~0x4;
    p->flags &= ~0x800;
    p->flags &= ~0x1000;
    p->flags &= ~0x100;
    p->flags &= ~0x200;
    p->flags &= ~0x4000;
    p->flags &= ~0x2000;
    p->flags &= ~0x8000;
    p->flags &= ~0x10000;
    p->flags &= ~0x20;
    p->flags |= 0x20000;
    p->flags &= ~0x40000;
    p->flags &= ~0x80000;
    p->flags |= 0x400000;
    p->flags &= ~0x2000000;
    p->flags &= ~0x4000000;
    D_801C005C &= ~0x40;
    D_801C005C &= ~0x80;
}
