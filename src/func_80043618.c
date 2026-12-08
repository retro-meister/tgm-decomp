#include "game.h"

typedef struct {
    char s[5];
} Str5;

extern const Str5 D_80070234;

s32 func_8006DA14(void *buf, s32 size, s32 addr);
void func_80044630(s32 arg0);
void func_80045088(void);

void func_80043618(void) {
    s32 zero;
    s32 i;
    s32 retry;
    char *buf;

    buf = (char *)0x1F800200;
    D_801C0068.unk_12 = 1;
    zero = 0;
    for (i = 0; i < 0x200; i++) {
        retry = 0;
        while (1) {
            if (func_8006DA14(&zero, 4, i * 4) == 4) {
                break;
            }
            if (++retry >= 10) {
                return;
            }
        }
    }
    strcpy(buf, (char *)0x1FBFFFF8);
    retry = 0;
    while (1) {
        if (func_8006DA14(buf, 4, 0) == 4) {
            break;
        }
        if (++retry >= 10) {
            return;
        }
    }
    retry = 0;
    while (1) {
        if (func_8006DA14(buf, 4, 4) == 4) {
            break;
        }
        if (++retry >= 10) {
            return;
        }
    }
    retry = 0;
    while (1) {
        if (func_8006DA14(&D_801859F0, 2, 8) == 2) {
            break;
        }
        if (++retry >= 10) {
            *(Str5 *)buf = D_80070234;
            func_8006DA14(buf, 4, 0);
            return;
        }
    }
    retry = 0;
    while (1) {
        if (func_8006DA14(&D_801859F0, 2, 0xA) == 2) {
            break;
        }
        if (++retry >= 10) {
            *(Str5 *)buf = D_80070234;
            func_8006DA14(buf, 4, 0);
            return;
        }
    }
    retry = 0;
    while (1) {
        if (func_8006DA14(&D_801C1204, 2, 0xC) == 2) {
            break;
        }
        if (++retry >= 10) {
            *(Str5 *)buf = D_80070234;
            func_8006DA14(buf, 4, 0);
            return;
        }
    }
    retry = 0;
    while (1) {
        if (func_8006DA14(&D_801C1204, 2, 0xE) == 2) {
            break;
        }
        if (++retry >= 10) {
            *(Str5 *)buf = D_80070234;
            func_8006DA14(buf, 4, 0);
            return;
        }
    }
    func_80044630(-1);
    func_80045088();
    D_80172378.unk_18 = 0;
    D_80172378.unk_14 = 0;
    D_80172378.unk_10 = 0;
    func_80020B34();
    D_801C0068.unk_12 = 0;
}
