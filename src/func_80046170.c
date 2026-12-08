#include "game.h"

s32 func_8005610C(const char *a, const char *b, s32 n);

extern char D_800702B0[];
extern char D_800702D8[4];
extern char *D_800747C8[];
extern char *D_800747E0[];

typedef struct {
    char s[4];
} Name4;

s32 func_80046170(char *arg0) {
    s16 i;

    for (i = 0; func_8005610C(D_800747C8[i], D_800702B0, 3) != 0; i++) {
        if (func_8005610C(D_800747C8[i], arg0, 3) == 0) {
            return 1;
        }
    }
    for (i = 0; func_8005610C(D_800747E0[i], D_800702B0, 3) != 0; i++) {
        if (func_8005610C(D_800747E0[i], arg0, 3) == 0) {
            *(Name4 *)arg0 = *(Name4 *)D_800702D8;
            return 0;
        }
    }
    return 0;
}
