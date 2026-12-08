#include "game.h"

typedef struct {
    char s[24];
} RomName;

typedef struct {
    RomName name;
    char nul;
} NameBuf;

void func_8004AD28(s16 x, s16 y, char *str, s32 color);

void func_80039548(void) {
    NameBuf buf[2];
    s16 i;
    s16 n;

    if (*(u8 *)0x1FBFFFFE & 2) {
        for (i = 0; i < 2; i++) {
            (buf + i)->name = ((RomName *)0x1FBFFFC0)[i];
            buf[i].nul = 0;
            for (n = strlen(buf[i].name.s); n >= 0 && (u8)buf[i].name.s[n] <= ' '; n--) {
                buf[i].name.s[n] = 0;
            }
            func_8004AD28(160 - strlen(buf[i].name.s) * 4, i * 12 + 0x90, buf[i].name.s, 9);
        }
    }
}
