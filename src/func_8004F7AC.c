#include "game.h"

typedef struct {
    u16 flags;
    u8 pad_02[2];
    s32 unk_04;
    u8 pad_08[0x78];
} Unk801F2000;

void func_80055CCC(void);
void func_80055CAC(s32 arg0);
void func_80055CDC(void);

void func_8004F7AC(s32 i) {
    Unk801F2000 *t = &((Unk801F2000 *)0x801F2000)[i];
    if (t->flags != 0) {
        t->flags = 0;
        func_80055CCC();
        func_80055CAC(t->unk_04);
        func_80055CDC();
    }
}
