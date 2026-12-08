#include "game.h"

typedef struct {
    s32 unk_00;
    u8 pad_04[0x28];
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    u8 pad_38[4];
    s32 unk_3C;
    s32 unk_40;
    s32 unk_44;
    s32 unk_48;
    s32 unk_4C;
    s32 unk_50;
    s32 unk_54;
    s32 unk_58;
} Unk80040E60;

void func_80040EB4(Unk80040E60 *arg0);

void func_80040E60(Unk80040E60 *arg0) {
    arg0->unk_34 = 0x1000;
    arg0->unk_30 = 0x1000;
    arg0->unk_2C = 0x1000;
    arg0->unk_00 = 0;
    arg0->unk_48 = 0;
    arg0->unk_4C = 0;
    arg0->unk_50 = 0;
    arg0->unk_3C = 0;
    arg0->unk_40 = 0;
    arg0->unk_44 = 0;
    arg0->unk_54 = 0;
    arg0->unk_58 = 0x4000;
    func_80040EB4(arg0);
}
