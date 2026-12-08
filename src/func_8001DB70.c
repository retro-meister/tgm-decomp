#include "game.h"

typedef struct {
    char name[12];
    void (*fn)(void);
} DebugMenuItem;

extern DebugMenuItem D_80072208[];

void func_8001E700(TILE *tiles, s32 x, s32 y, s32 w, s32 h, s16 z);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);
u16 func_80051738(void (*fn)(void), s32 arg1, u16 *done);

void func_8001DB70(void) {
    TILE tiles[2];
    u16 done;
    s32 prev;
    u8 active;
    s16 sel;
    s32 pad;
    s32 now;
    s32 i;
    s32 color;

    active = 0;
    sel = 0;
    done = 0;
    prev = 0;
    while (1) {
        func_8005186C();
        if (!(D_801859A0 & 2)) {
            continue;
        }
        pad = D_801C2120[0] | D_801C2120[1];
        now = func_8006DCC8();
        if ((~prev & now & 1) && (D_801C2128[0] & 0x800)) {
            active ^= 1;
            if (active == 1) {
                D_801C005C |= 2;
            } else {
                D_801C005C &= ~2;
            }
            D_801C1208 = D_801C005C;
        }
        prev = now;
        if (!active) {
            continue;
        }
        if (pad & 0x1000) {
            sel--;
            if (sel < 0) {
                sel = 0;
                while (D_80072208[sel + 1].fn != NULL) {
                    sel++;
                }
            }
        }
        if (pad & 0x4000) {
            sel++;
            if (D_80072208[sel].fn == NULL) {
                sel = 0;
            }
        }
        for (i = 0; D_80072208[i].fn != NULL; i++) {
            color = (i == sel) * 2;
            func_8004AD28(0xA0 - strlen(D_80072208[i].name) * 4, 0x80 + i * 8, D_80072208[i].name, color);
        }
        func_8001E700(tiles, 0x74, 0x80, 0x58, (s16)(i * 8), 5);
        if (!(pad & 0x20)) {
            continue;
        }
        done = func_80051738(D_80072208[sel].fn, 1, &done);
        if (!done) {
            continue;
        }
        while (done != 0) {
            func_8005186C();
        }
    }
}
