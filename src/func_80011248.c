#include "game.h"

typedef struct {
    u8 pad_00[0x24];
    u8 unk_24;
    u8 unk_25;
    u8 pad_26[0x02];
    s16 unk_28;
    s16 unk_2A;
    u8 pad_2C[0x04];
    u32 flags;
    u8 unk_34;
    u8 pad_35[0x87];
    s16 field[22][12];
} Player;

extern s32 D_80172328[6][2];

void func_8001085C(Player *p);
void func_80010DBC(Player *p);

void func_80011248(Player *p) {
    s32 i;
    s32 id;
    s32 r;

    id = p->unk_34;
    switch (p->unk_25) {
    case 0:
        p->unk_25 = 1;
        p->unk_28 = 1;
        p->unk_2A = 4;
        for (i = 0; i < 6; i++) {
            D_80172328[i][id] = 0;
        }
    case 1:
        r = p->unk_28;
        p->unk_25++;
        for (i = 0; i < 11; i++) {
            if (p->field[r][i] != 0) {
                p->field[r][i] = 1;
            }
        }
        p->unk_2A = 4;
        break;
    case 2:
        if (--p->unk_2A == 0) {
            if (++p->unk_28 >= 22) {
                p->unk_25 = 0;
                p->unk_24++;
            } else {
                p->unk_25 = 1;
            }
        }
        break;
    }
    if (p->flags & 8) {
        return;
    }
    if (D_801C1208 & 0x100) {
        func_8001085C(p);
    } else if (!(D_801C1208 & 0x800)) {
        return;
    }
    func_80010DBC(p);
}
