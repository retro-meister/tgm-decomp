#include "game.h"

typedef struct {
    u8 disp[0x14];
    u8 draw[0x5C];
    u32 ot[0x41A];
} DB;

extern u8 D_8017688C;
extern u32 D_801859A0;
extern DB *D_80179768;

void func_80041D6C(void);
void func_800598C8(void *disp);
void func_800596FC(void *draw);
void func_8005968C(u32 *ot);
void func_80059584(u32 *ot, s32 n);

void func_80041C88(void) {
    DB *prev;

    if (D_8017688C == 2) {
        D_8017688C = 1;
    }
    if (D_801859A0 & 4) {
        D_8017688C = 1;
    }
    if (D_8017688C) {
        func_80041D6C();
        return;
    }
    prev = D_80179768;
    D_80179770 ^= 1;
    D_80179768 = &((DB *)0x801E8000)[D_80179770];
    func_800598C8(D_80179768->disp);
    func_800596FC(D_80179768->draw);
    func_8005968C(&prev->ot[0x419]);
    func_80059584(D_80179768->ot, 0x41A);
}
