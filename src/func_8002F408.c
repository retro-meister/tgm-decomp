#include "game.h"

extern u8 *D_80179768;
extern u8 D_8017230C;
extern MATRIX *D_801C2150;
extern u16 D_8017947C[];

void func_80031010(MATRIX *m);
void func_80031210(s32 x, s32 y, s32 z);
void func_80031250(s32 x, s32 y, s32 z);
void func_800313D8(s32 angle, u8 axis);
void func_8006038C(MATRIX *a, MATRIX *b, MATRIX *c);
void func_80060C3C(MATRIX *m);
void func_80060CCC(MATRIX *m);
void func_80050BD0(s32 obj, void *ot, s32 idx);
void func_8002F5A0(void);
void func_8002F6B8(s32 obj, s32 idx, u16 *angles);

void func_8002F408(void) {
    func_80031010(NULL);
    func_80031210(0, -40, -400);
    func_80031250(200, 200, 200);
    func_800313D8(0x800, 'x');
    func_8006038C(D_801C2150, D_801C1218, D_801C2148);
    func_80060C3C(D_801C2148);
    func_80060CCC(D_801C2148);
    switch (D_8017230C) {
    case 0:
        func_80050BD0(0x801CEEC4, D_80179768 + 0x170, D_80179770);
        break;
    case 1:
        func_80050BD0(0x801CF564, D_80179768 + 0x170, D_80179770);
        func_8002F5A0();
        break;
    case 2:
        func_80050BD0(0x801CB604, D_80179768 + 0x170, D_80179770);
        break;
    case 3:
        func_80050BD0(0x801CC744, D_80179768 + 0x170, D_80179770);
        break;
    case 4:
        func_80050BD0(0x801CBD60, D_80179768 + 0x170, D_80179770);
        break;
    case 5:
        func_80050BD0(0x801CDB04, D_80179768 + 0x170, D_80179770);
        func_8002F6B8(0x801D8C40, 0, D_8017947C);
        func_8002F6B8(0x801DBBD8, 1, D_8017947C);
        break;
    case 6:
        func_80050BD0(0x801CF284, D_80179768 + 0x170, D_80179770);
        break;
    }
}
