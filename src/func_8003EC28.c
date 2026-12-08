#include "game.h"

void func_800637A4(void);
void func_800639A4(s32 l, s32 r);
void func_80063C24(void);
void func_800652E4(s32 arg0);

extern s16 *D_800741AC;
extern s16 D_8012B588;
extern s8 D_8013C744;
extern s8 D_8013C745;
extern s8 D_8013C746;
extern u16 D_8013C748[8];
extern s16 D_801C5C00[8];

void func_8003EC28(void) {
    s32 i;

    D_8013C745 = 0;
    D_8013C744 = 0;
    D_8013C746 = 0;
    for (i = 0; i < 8; i++) {
        D_8013C748[i] = 0xFFFF;
    }
    for (i = 0; i < 16; i++) {
        func_8006289C(0);
    }
    *D_800741AC = 0x4000;
    for (i = 0; i < 16; i++) {
        func_8006289C(0);
    }
    func_800637A4();
    func_800652E4(1);
    func_80063C24();
    func_800639A4(0x7F, 0x7F);
    D_8012B588 = 8;
    for (i = 7; i >= 0; i--) {
        D_801C5C00[i] = -1;
    }
}
