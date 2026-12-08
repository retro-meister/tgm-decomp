#include "game.h"

extern u16 *D_800741B0;
extern u8 D_8013C744;
extern u8 D_8013C745;
extern u8 D_8013C746;
extern u16 D_8013C748[8];

void func_8003ED18(void) {
    if (D_8013C744 != D_8013C745) {
        switch (D_8013C746) {
        case 2:
            D_8013C746 = 1;
            *D_800741B0 = D_8013C748[D_8013C744] >> 8;
            break;
        case 1:
            D_8013C746 = 0;
            *D_800741B0 = (u8)D_8013C748[D_8013C744];
            D_8013C748[D_8013C744] = 0xFFFF;
            D_8013C744 = (D_8013C744 + 1) & 7;
            break;
        case 0:
            D_8013C746 = 2;
            break;
        }
    }
}
