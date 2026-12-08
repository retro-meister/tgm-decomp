#include "game.h"

typedef struct {
    s16 x;
    s16 y;
    char *str;
} MenuEntry;

extern char D_8006EA50[];
extern char D_8006EC58[];
extern char D_8006EC88[];
extern char D_8006ECA8[];
extern char D_8006ECC8[];
extern char D_8006ECD4[];
extern char D_8006ECF8[];
extern MenuEntry D_80072650[];
extern char *D_80072678[];
extern char *D_800726C0[];
extern char *D_800726CC[];
extern char *D_800726DC[];
extern char *D_800726EC[];
extern char *D_800726F4[];

void func_8003EDF4(s32 id);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);

void func_8002D9B8(void) {
    s32 i;
    s32 cur;

    if (D_801C2120[0] & 0x1000) {
        if (D_801711D4->state[3]-- <= 0) {
            D_801711D4->state[3] = 4;
        }
    }
    if (D_801C2120[0] & 0x4000) {
        D_801711D4->state[3]++;
        if (D_801711D4->state[3] >= 5) {
            D_801711D4->state[3] = 0;
        }
    }
    if (D_801C2120[0] & 0x8080) {
        switch (D_801711D4->state[3]) {
        case 0:
            cur = D_801711D4->unk_58 & 0x1F;
            if (--cur < 0) {
                switch (D_801C0068.region) {
                case 4:
                    cur = 2;
                    break;
                case 5:
                    cur = 3;
                    break;
                case 0:
                default:
                    cur = 17;
                    break;
                }
            }
            D_801711D4->unk_58 = (D_801711D4->unk_58 & ~0x1F) | cur;
            break;
        case 1:
            cur = (D_801711D4->unk_58 >> 8) & 3;
            if (--cur < 0) {
                cur = 2;
            }
            D_801711D4->unk_58 = (D_801711D4->unk_58 & ~0x300) | (cur << 8);
            break;
        case 2:
            D_801711D4->unk_58 ^= 0x40;
            break;
        case 3:
            D_801711D4->unk_58 ^= 0x80;
            if ((D_801711D4->unk_58 >> 7) & 1) {
                func_8003EDF4(0x3001);
            } else {
                func_8003EDF4(0x3000);
            }
            break;
        }
    }
    if (D_801C2120[0] & 0x2010) {
        switch (D_801711D4->state[3]) {
        case 0:
            cur = D_801711D4->unk_58 & 0x1F;
            switch (D_801C0068.region) {
            case 4:
                if (++cur >= 3) {
                    cur = 0;
                }
                break;
            case 5:
                if (++cur >= 4) {
                    cur = 0;
                }
                break;
            case 0:
            default:
                if (++cur >= 18) {
                    cur = 0;
                }
                break;
            }
            D_801711D4->unk_58 = (D_801711D4->unk_58 & ~0x1F) | cur;
            break;
        case 1:
            cur = (D_801711D4->unk_58 >> 8) & 3;
            if (++cur >= 3) {
                cur = 0;
            }
            D_801711D4->unk_58 = (D_801711D4->unk_58 & ~0x300) | (cur << 8);
            break;
        case 2:
            D_801711D4->unk_58 ^= 0x40;
            break;
        case 3:
            D_801711D4->unk_58 ^= 0x80;
            if ((D_801711D4->unk_58 >> 7) & 1) {
                func_8003EDF4(0x3001);
            } else {
                func_8003EDF4(0x3000);
            }
            break;
        }
    }
    if (D_801711D4->state[3] == 4 && (D_801C2120[0] & 0x80)) {
        D_801711D4->state[1]--;
    }
    func_8004AD28(0x40, 0x18, D_8006EC58, 0);
    func_8004AD28(0x78, 0xD0, D_8006EC88, 0);
    if (D_801711D4->state[3] == 4) {
        func_8004AD28(0x78, 0xD8, D_8006ECA8, 6);
        func_8004AD28(0xF0, 0xE0, D_8006ECC8, 6);
    } else {
        func_8004AD28(0x78, 0xD8, D_8006ECD4, 0);
        func_8004AD28(0xF0, 0xE0, D_8006ECF8, 0);
    }
    for (i = 0; i < 5; i++) {
        if (D_801711D4->state[3] == i) {
            func_8004AD28(D_80072650[i].x, D_80072650[i].y, D_80072650[i].str, 1);
        } else {
            func_8004AD28(D_80072650[i].x, D_80072650[i].y, D_80072650[i].str, 0);
        }
    }
    cur = D_801711D4->unk_58 & 0x1F;
    switch (D_801C0068.region) {
    case 4:
        func_8004AD28(0xD0, 0x30, D_800726C0[cur], (cur != (D_801859F0 & 0x1F)) * 2);
        break;
    case 5:
        func_8004AD28(0xD0, 0x30, D_800726CC[cur], (cur != (D_801859F0 & 0x1F)) * 2);
        break;
    case 0:
    default:
        func_8004AD28(0xD0, 0x30, D_80072678[cur], (cur != (D_801859F0 & 0x1F)) * 2);
        break;
    }
    cur = (D_801711D4->unk_58 >> 8) & 3;
    func_8004AD28(0xD0, 0x40, D_800726F4[cur], (cur != ((D_801859F0 >> 8) & 3)) * 2);
    cur = (D_801711D4->unk_58 >> 6) & 1;
    func_8004AD28(0xD0, 0x50, D_800726DC[cur], (cur != ((D_801859F0 >> 6) & 1)) * 2);
    cur = (D_801711D4->unk_58 & 0x80) >> 7;
    func_8004AD28(0xD0, 0x60, D_800726EC[cur], (cur != ((D_801859F0 & 0x80) >> 7)) * 2);
    func_8004AD28(0x48, D_801711D4->state[3] * 0x10 + 0x30, D_8006EA50, 1);
}
