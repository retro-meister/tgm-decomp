#include "common.h"

typedef struct {
    s32 mode;
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    s16 unk_0A;
    s16 unk_0C;
    s16 unk_0E;
    s16 pad[12];
} Unk800558DC;

void func_800558DC(Unk800558DC *arg);

void func_8003EE68(s16 arg0) {
    Unk800558DC s;

    s.mode = 15;
    s.unk_0E = arg0;
    s.unk_0C = arg0;
    s.unk_06 = arg0;
    s.unk_04 = arg0;
    s.unk_0A = 0;
    s.unk_08 = 0;
    func_800558DC(&s);
}
