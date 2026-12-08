#include "game.h"

typedef struct {
    s16 x;
    s16 y;
    char *str;
} MenuEntry;

extern char D_8006EA50[];
extern char D_8006EC88[];
extern char D_8006ECA8[];
extern char D_8006ECC8[];
extern char D_8006ECD4[];
extern char D_8006ECF8[];
extern char D_8006ED7C[];
extern char D_8006EDA8[];
extern MenuEntry D_80072700[];
extern char *D_80072718[];
extern char *D_80072724[];

void func_8004AD28(s32 x, s32 y, char *str, s32 color);

void func_8002DFCC(void) {
    s32 i;
    s32 cur;
    s32 sys;

    for (i = 0; i < 3; i++) {
        if (D_801711D4->state[3] == i) {
            func_8004AD28(D_80072700[i].x, D_80072700[i].y, D_80072700[i].str, 1);
        } else {
            func_8004AD28(D_80072700[i].x, D_80072700[i].y, D_80072700[i].str, 0);
        }
    }
    if (D_801C2120[0] & 0x1000) {
        D_801711D4->state[3]--;
        if (D_801711D4->state[3] == 0xFFFF) {
            D_801711D4->state[3] = 2;
        }
    }
    if (D_801C2120[0] & 0x4000) {
        D_801711D4->state[3]++;
        if (D_801711D4->state[3] >= 3) {
            D_801711D4->state[3] = 0;
        }
    }
    if (D_801C2120[0] & 0x8080) {
        switch (D_801711D4->state[3]) {
        case 0:
            cur = (D_801711D4->unk_5A >> 2) & 1;
            cur = !cur;
            D_801711D4->unk_5A = (D_801711D4->unk_5A & ~4) | (cur << 2);
            break;
        case 1:
            cur = D_801711D4->unk_5A & 3;
            if (--cur < 0) {
                cur = 2;
            }
            D_801711D4->unk_5A = (D_801711D4->unk_5A & ~3) | cur;
            break;
        }
    }
    if (D_801C2120[0] & 0x2010) {
        switch (D_801711D4->state[3]) {
        case 0:
            cur = (D_801711D4->unk_5A >> 2) & 1;
            cur = !cur;
            D_801711D4->unk_5A = (D_801711D4->unk_5A & ~4) | (cur << 2);
            break;
        case 1:
            cur = D_801711D4->unk_5A & 3;
            if (++cur >= 3) {
                cur = 0;
            }
            D_801711D4->unk_5A = (D_801711D4->unk_5A & ~3) | cur;
            break;
        }
    }
    if ((D_801C2120[0] & 0x80) && D_801711D4->state[3] == 2) {
        D_801711D4->state[1]--;
    }
    func_8004AD28(0x50, 0x18, D_8006ED7C, 0);
    func_8004AD28(0x78, 0xD0, D_8006EC88, 0);
    if (D_801711D4->state[3] == 2) {
        func_8004AD28(0x78, 0xD8, D_8006ECA8, 6);
        func_8004AD28(0xF0, 0xE0, D_8006ECC8, 6);
    } else {
        func_8004AD28(0x78, 0xD8, D_8006ECD4, 0);
        func_8004AD28(0xF0, 0xE0, D_8006ECF8, 0);
    }
    cur = (D_801711D4->unk_5A >> 2) & 1;
    sys = (D_801C1204 >> 2) & 1;
    sprintf((char *)0x1F800000, D_8006EDA8, D_80072724[cur]);
    func_8004AD28(0xF8, 0x30, (char *)0x1F800000, (cur ^ sys) * 2);
    cur = D_801711D4->unk_5A & 3;
    sys = D_801C1204 & 3;
    sprintf((char *)0x1F800000, D_8006EDA8, D_80072718[cur]);
    func_8004AD28(0xF8, 0x40, (char *)0x1F800000, (cur != sys) * 2);
    func_8004AD28(0x48, D_801711D4->state[3] * 0x10 + 0x30, D_8006EA50, 1);
}
