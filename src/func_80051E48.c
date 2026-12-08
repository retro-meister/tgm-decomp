#include "common.h"

typedef struct {
    s32 unk_00;
    s16 unk_04;
    s16 unk_06;
} Unk8007A0F0;

extern Unk8007A0F0 D_8007A0F0[];
u16 func_80058678(s32 a, s32 b);

u16 func_80051E48(s32 arg0, s32 arg1) {
    return func_80058678(D_8007A0F0[arg0].unk_04, D_8007A0F0[arg0].unk_06 + arg1);
}
