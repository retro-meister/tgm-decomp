#include "game.h"

typedef struct {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
    u16 data[1];
} Unk80050090;

s32 func_8005747C(u16 *data, s32 arg1, s32 arg2, s32 x, s32 y, s32 w, s32 h);
void func_80059098(s32 mode);

u16 func_80050090(Unk80050090 *arg0, s16 x, s16 y) {
    u16 ret = func_8005747C(arg0->data, arg0->unk_02, 0, x, y, arg0->unk_04, arg0->unk_06);
    func_80059098(0);
    return ret;
}
