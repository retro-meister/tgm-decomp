#include "game.h"

typedef struct {
    u8 disp[0x14];
    u8 draw[0x5C];
    u32 ot[0x41A];
} DB;

extern DB *D_80179768;

void func_800598C8(void *disp);
void func_800596FC(void *draw);
void func_8005968C(u32 *ot);
void func_80059584(u32 *ot, s32 n);
void func_80059098(s32 arg0);

void func_80041D6C(void) {
    DB *prev;

    prev = D_80179768;
    D_80179770 ^= 1;
    D_80179768 = &((DB *)0x801E8000)[D_80179770];
    while (D_8017688C == 1) {
        if (D_801C2120[0] & 0x800) {
            D_801C2120[1] = 0;
            D_801C2128[1] = 0;
            D_801C2120[0] = 0;
            D_801C2128[0] = 0;
            D_8017688C = 2;
        }
        if (!(D_801859A0 & 4)) {
            D_8017688C = 0;
        }
        func_800598C8(D_80179768->disp);
        func_800596FC(D_80179768->draw);
        func_8005968C(&prev->ot[0x419]);
        func_80059584(D_80179768->ot, 0x41A);
        func_80059098(0);
        func_8006289C(0);
    }
}
