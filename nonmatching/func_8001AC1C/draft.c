#include "game.h"

typedef struct {
    s32 unk_00;
    u8 pad_04[0x08];
    u8 unk_0C;
    u8 pad_0D[0x04];
    u8 unk_11;
    u8 pad_12[0x0E];
    s16 unk_20;
    s16 unk_22;
} SceneState;

extern SceneState D_80172300;
extern u8 D_80170370[];
extern u8 D_801C006E;

void func_800100C4(void);
void func_8003A74C(void *arg0);

void func_8001AC1C(void) {
    PlayerState *p;
    s32 i;
    s32 j;

    D_80172301 = 1;
    func_800100C4();
    func_8003A74C(D_80170370);
    if (D_801C1208 & 0x200) {
        D_80176938[0].unk_24 = 2;
        p = &D_80176938[0];
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 12; j++) {
                if (i == 0 || j == 0 || j == 11) {
                    p->field[i][j] = 1;
                } else {
                    p->field[i][j] = 0;
                }
            }
        }
    } else if (D_801C1208 & 0x400) {
        D_80176938[1].unk_24 = 2;
        p = &D_80176938[1];
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 12; j++) {
                if (i == 0 || j == 0 || j == 11) {
                    p->field[i][j] = 1;
                } else {
                    p->field[i][j] = 0;
                }
            }
        }
    }
    if (D_801C1208 & 0x10000) {
        D_801C005C &= ~0x10000;
        p->flags |= 0x800000;
    } else {
        p->flags &= ~0x800000;
    }
    if (D_801C1208 & 0x40000) {
        D_801C005C &= ~0x40000;
        p->flags |= 0x1000000;
    } else {
        p->flags &= ~0x1000000;
    }
    if (D_801C1208 & 0x80000) {
        D_801C005C &= ~0x80000;
        p->flags |= 0x8000000;
    } else {
        p->flags &= ~0x8000000;
    }
    if (D_801C1208 & 0x100000) {
        D_801C005C &= ~0x100000;
        p->flags |= 0x10000000;
    } else {
        p->flags &= ~0x10000000;
    }
    if (D_801C1208 & 0x200000) {
        D_801C005C &= ~0x200000;
        p->flags |= 0x20000000;
    } else {
        p->flags &= ~0x20000000;
    }
    if (D_801C1208 & 0x800000) {
        D_801C005C &= ~0x800000;
        p->flags |= 0x40000000;
    } else {
        p->flags &= ~0x40000000;
    }
    D_80172300.unk_22 = 0;
    D_80172300.unk_20 = 0;
    D_80172300.unk_0C = 0;
    D_80172300.unk_11 = 0xFF;
    D_801C006E = 0;
    D_801C005C |= 0x800;
    D_801C005C |= 0x20;
    D_801C005C &= ~0x4000;
    D_801C005C &= ~0x400000;
}
