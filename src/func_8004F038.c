#include "game.h"

void func_80031558(void);
void func_8004F724(s16 arg0);
void func_8004F808(void (*fn)(void));
void func_8001A9E4(void);

void func_8004F038(void) {
    func_80031558();
    D_801C0068.unk_03 = 0;
    D_801C0068.unk_06 = 1;
    func_8004F724(1);
    func_8004F808(func_8001A9E4);
    while (1) {
        func_8004F724(1);
    }
}
