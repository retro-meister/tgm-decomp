#include "game.h"

typedef struct {
    u8 mode;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
} GameMode;

void func_80031558(void);
void func_8004F724(s16 arg0);
void func_8004F808(void (*fn)(void));
void func_8001A9E4(void);

void func_8004F038(void) {
    GameMode *gm;
    func_80031558();
    gm = (GameMode *)&D_801C0068;
    gm->unk_03 = 0;
    gm->unk_06 = 1;
    func_8004F724(1);
    func_8004F808(func_8001A9E4);
    while (1) {
        func_8004F724(1);
    }
}
