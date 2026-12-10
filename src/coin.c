#include "game.h"

void ZnCoinOutSet2(s32 arg0);
void ZnCoinOutClear2(s32 arg0);
s32 ZnEepromWrite(void *buf, s32 size, s32 offset);
extern u16 g_frame_count;
extern s32 g_play_time;
void ZnCoinOutSet(u8 bits);
void ZnCoinOutClear(u8 bits);

void func_8001EDD8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001F2A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001F5C0(s32 player);
void func_8001F8D0(s32 arg0);
void func_8001FD80(s32 arg0, s32 arg1, s32 arg2);
void func_800200B4(s32 arg0);
void func_80020120(s32 mask, s32 id);
void func_800202C4(s32 mask, s32 id);
void func_800207BC(s32 arg0);
void func_80020CD8(void);

void func_8001E8DC(void) {
    ZnSystemRead();
    func_80020CD8();
    if (g_sys.test_mode == 1) {
        return;
    }
    switch ((g_system_settings >> 8) & 3) {
    case 1:
        func_800207BC(1);
        if (!(g_coin.flags & 1)) {
            func_80020120(1, 0);
        } else {
            func_8001EDD8(1, 2, 0, 1);
        }
        func_8001F5C0(0);
        func_8001FD80(0, 2, 1);
        if (!(g_coin.flags & 2)) {
            func_80020120(2, 1);
        } else {
            func_8001EDD8(2, 0x20, 1, 2);
        }
        func_8001F5C0(1);
        func_8001FD80(1, 0x20, 2);
        break;
    case 0:
        func_800207BC(0);
        if (!(g_coin.flags & 3)) {
            func_800202C4(1, 0);
        } else {
            func_8001F2A8(1, 2, 0, 1);
        }
        func_8001F8D0(0);
        func_800200B4(0);
        if (!(g_coin.flags & 3)) {
            func_800202C4(2, 0);
        } else {
            func_8001F2A8(2, 2, 0, 1);
        }
        func_8001F8D0(0);
        func_800200B4(0);
        break;
    case 2:
        func_800207BC(0);
        if (!(g_coin.flags & 1)) {
            func_80020120(1, 0);
        } else {
            func_8001EDD8(1, 2, 0, 1);
        }
        func_8001F8D0(0);
        func_8001FD80(0, 2, 1);
        break;
    }
}

void func_8001EB00(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    g_coin.flags ^= arg3;
    ZnCoinOutSet2(arg1);
}

void func_8001EB30(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 mode = g_system_settings & 0x1F;

    switch (mode) {
    case 0:
    case 1:
        if (g_coin.credits[arg2] + (mode + 1) < 10) {
            g_coin.flags ^= arg3;
            ZnCoinOutSet2(arg1);
        }
        break;
    case 2:
        if (g_coin.credits[arg2] < 9) {
            g_coin.flags ^= arg3;
            ZnCoinOutSet2(arg1);
        }
        break;
    }
    func_80020120(arg0, arg2);
}

void func_8001EC0C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 mode = g_system_settings & 0x1F;

    switch (mode) {
    case 0:
    case 1:
    case 2:
        if (g_coin.credits[arg2] + (mode + 1) < 10) {
            g_coin.flags ^= arg3;
            ZnCoinOutSet2(arg1);
        }
        break;
    case 3:
        if (g_coin.credits[arg2] < 9) {
            g_coin.flags ^= arg3;
            ZnCoinOutSet2(arg1);
        }
        break;
    }
    func_80020120(arg0, arg2);
}

void func_8001ECE8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    switch (g_system_settings & 0x1F) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        if (g_coin.credits[arg2] + ((g_system_settings & 0x1F) + 1) < 10) {
            g_coin.flags ^= arg3;
            ZnCoinOutSet2(arg1);
        }
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        if (g_coin.credits[arg2] < 9) {
            g_coin.flags ^= arg3;
            ZnCoinOutSet2(arg1);
        }
        break;
    case 17:
        break;
    }
    func_80020120(arg0, arg2);
}

void func_8001EDD8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 n;

    switch (g_sys.region) {
    case 4:
        n = g_system_settings & 0x1F;
        switch (n) {
        case 0:
        case 1:
            if (g_coin.credits[arg2] + (n + 1) < 10) {
                g_coin.flags ^= arg3;
                ZnCoinOutSet2(arg1);
            }
            break;
        case 2:
            if (g_coin.credits[arg2] < 9) {
                g_coin.flags ^= arg3;
                ZnCoinOutSet2(arg1);
            }
            break;
        }
        break;
    case 5:
        n = g_system_settings & 0x1F;
        switch (n) {
        case 0:
        case 1:
        case 2:
            if (g_coin.credits[arg2] + (n + 1) < 10) {
                g_coin.flags ^= arg3;
                ZnCoinOutSet2(arg1);
            }
            break;
        case 3:
            if (g_coin.credits[arg2] < 9) {
                g_coin.flags ^= arg3;
                ZnCoinOutSet2(arg1);
            }
            break;
        }
        break;
    case 0:
    default:
        switch (g_system_settings & 0x1F) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            if (g_coin.credits[arg2] + ((g_system_settings & 0x1F) + 1) < 10) {
                g_coin.flags ^= arg3;
                ZnCoinOutSet2(arg1);
            }
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            if (g_coin.credits[arg2] < 9) {
                g_coin.flags ^= arg3;
                ZnCoinOutSet2(arg1);
            }
            break;
        case 17:
            break;
        }
        break;
    }
    func_80020120(arg0, arg2);
}

void func_8001EFCC(void) {
    g_coin.flags ^= 3;
    ZnCoinOutSet2(2);
    ZnCoinOutSet2(0x20);
}

void func_8001F004(s32 arg0, s32 arg1, s32 arg2) {
    s32 mode = g_system_settings & 0x1F;
    s32 n;

    switch (mode) {
    case 0:
    case 1:
        n = g_coin.credits[0] + 1;
        if (n + mode < 10) {
            g_coin.flags ^= 3;
            ZnCoinOutSet2(2);
            ZnCoinOutSet2(0x20);
        }
        break;
    case 2:
        if (g_coin.credits[0] < 9) {
            g_coin.flags ^= 3;
            ZnCoinOutSet2(2);
            ZnCoinOutSet2(0x20);
        }
        break;
    }
    func_800202C4(arg0, arg2);
}

void func_8001F0E0(s32 arg0, s32 arg1, s32 arg2) {
    s32 mode = g_system_settings & 0x1F;
    s32 n;

    switch (mode) {
    case 0:
    case 1:
    case 2:
        n = g_coin.credits[0] + 1;
        if (n + mode < 10) {
            g_coin.flags ^= 3;
            ZnCoinOutSet2(2);
            ZnCoinOutSet2(0x20);
        }
        break;
    case 3:
        if (g_coin.credits[0] < 9) {
            g_coin.flags ^= 3;
            ZnCoinOutSet2(2);
            ZnCoinOutSet2(0x20);
        }
        break;
    }
    func_800202C4(arg0, arg2);
}

void func_8001F1BC(s32 arg0, s32 arg1, s32 arg2) {
    switch (g_system_settings & 0x1F) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        if (g_coin.credits[0] + ((g_system_settings & 0x1F) + 1) < 10) {
            g_coin.flags ^= 3;
            ZnCoinOutSet2(2);
            ZnCoinOutSet2(0x20);
        }
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        if (g_coin.credits[0] < 9) {
            g_coin.flags ^= 3;
            ZnCoinOutSet2(2);
            ZnCoinOutSet2(0x20);
        }
        break;
    case 17:
        break;
    }
    func_800202C4(arg0, arg2);
}

void func_8001F2A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 n;

    switch (g_sys.region) {
    case 4:
        n = g_system_settings & 0x1F;
        switch (n) {
        case 0:
        case 1:
            if (g_coin.credits[0] + (n + 1) < 10) {
                g_coin.flags ^= 3;
                ZnCoinOutSet2(2);
                ZnCoinOutSet2(0x20);
            }
            break;
        case 2:
            if (g_coin.credits[0] < 9) {
                g_coin.flags ^= 3;
                ZnCoinOutSet2(2);
                ZnCoinOutSet2(0x20);
            }
            break;
        }
        break;
    case 5:
        n = g_system_settings & 0x1F;
        switch (n) {
        case 0:
        case 1:
        case 2:
            if (g_coin.credits[0] + (n + 1) < 10) {
                g_coin.flags ^= 3;
                ZnCoinOutSet2(2);
                ZnCoinOutSet2(0x20);
            }
            break;
        case 3:
            if (g_coin.credits[0] < 9) {
                g_coin.flags ^= 3;
                ZnCoinOutSet2(2);
                ZnCoinOutSet2(0x20);
            }
            break;
        }
        break;
    case 0:
    default:
        switch (g_system_settings & 0x1F) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            if (g_coin.credits[0] + ((g_system_settings & 0x1F) + 1) < 10) {
                g_coin.flags ^= 3;
                ZnCoinOutSet2(2);
                ZnCoinOutSet2(0x20);
            }
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            if (g_coin.credits[0] < 9) {
                g_coin.flags ^= 3;
                ZnCoinOutSet2(2);
                ZnCoinOutSet2(0x20);
            }
            break;
        case 17:
            break;
        }
        break;
    }
    func_800202C4(arg0, arg2);
}

void func_8001F490(s32 arg0) {
    s32 mode = g_system_settings & 0x1F;

    switch (mode) {
    case 0:
    case 1: {
        u8 n = g_coin.coins[arg0] * (mode + 1);

        g_coin.coins[arg0] = 0;
        g_coin.credits[arg0] += n;
        break;
    }
    case 2: {

        if (g_coin.coins[arg0] > 18) {
            g_coin.coins[arg0] = 18;
        }
        g_coin.credits[arg0] = g_coin.coins[arg0] >> 1;
        break;
    }
    }
}

void func_8001F528(s32 arg0) {
    s32 mode = g_system_settings & 0x1F;

    switch (mode) {
    case 0:
    case 1:
    case 2: {
        u8 n = g_coin.coins[arg0] * (mode + 1);

        g_coin.coins[arg0] = 0;
        g_coin.credits[arg0] += n;
        break;
    }
    case 3: {

        if (g_coin.coins[arg0] > 18) {
            g_coin.coins[arg0] = 18;
        }
        g_coin.credits[arg0] = g_coin.coins[arg0] >> 1;
        break;
    }
    }
}

void func_8001F5C0(s32 player) {
    s32 n;

    switch (g_sys.region) {
    case 4:
        n = g_system_settings & 0x1F;
        switch (n) {
        case 0:
        case 1:
            g_coin.credits[player] += g_coin.coins[player] * (n + 1);
            g_coin.coins[player] = 0;
            break;
        case 2:
            if (g_coin.coins[player] > 18) {
                g_coin.coins[player] = 18;
            }
            g_coin.credits[player] = g_coin.coins[player] >> 1;
            break;
        }
        break;
    case 5:
        n = g_system_settings & 0x1F;
        switch (n) {
        case 0:
        case 1:
        case 2:
            g_coin.credits[player] += g_coin.coins[player] * (n + 1);
            g_coin.coins[player] = 0;
            break;
        case 3:
            if (g_coin.coins[player] > 18) {
                g_coin.coins[player] = 18;
            }
            g_coin.credits[player] = g_coin.coins[player] >> 1;
            break;
        }
        break;
    default:
        switch (g_system_settings & 0x1F) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            g_coin.credits[player] += g_coin.coins[player] * ((g_system_settings & 0x1F) + 1);
            g_coin.coins[player] = 0;
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            if (((g_system_settings & 0x1F) - 7) * 9 < g_coin.coins[player]) {
                g_coin.coins[player] = ((g_system_settings & 0x1F) - 7) * 9;
            }
            g_coin.credits[player] = g_coin.coins[player] / ((g_system_settings & 0x1F) - 7);
            break;
        case 17:
            break;
        }
        break;
    }
}

void func_8001F7A0(void) {
    s32 mode = g_system_settings & 0x1F;

    switch (mode) {
    case 0:
    case 1:
    {
        u8 n = g_coin.coins[0] * (mode + 1);

        g_coin.coins[0] = 0;
        g_coin.credits[1] = g_coin.credits[0] += n;
        break;
    }
    case 2:
        if (g_coin.coins[0] > 18) {
            g_coin.coins[0] = 18;
        }
        g_coin.credits[1] = g_coin.credits[0] = g_coin.coins[0] >> 1;
        break;
    }
}

void func_8001F838(void) {
    s32 mode = g_system_settings & 0x1F;

    switch (mode) {
    case 0:
    case 1:
    case 2:
    {
        u8 n = g_coin.coins[0] * (mode + 1);

        g_coin.coins[0] = 0;
        g_coin.credits[1] = g_coin.credits[0] += n;
        break;
    }
    case 3:
        if (g_coin.coins[0] > 18) {
            g_coin.coins[0] = 18;
        }
        g_coin.credits[1] = g_coin.credits[0] = g_coin.coins[0] >> 1;
        break;
    }
}

void func_8001F8D0(s32 arg0) {
    s32 n;
    s32 k;

    switch (g_sys.region) {
    case 4:
        n = g_system_settings & 0x1F;
        switch (n) {
        case 0:
        case 1:
            g_coin.credits[0] += g_coin.coins[0] * (n + 1);
            g_coin.coins[0] = 0;
            g_coin.credits[1] = g_coin.credits[0];
            break;
        case 2:
            if (g_coin.coins[0] > 18) {
                g_coin.coins[0] = 18;
            }
            g_coin.credits[0] = g_coin.coins[0] / 2;
            g_coin.credits[1] = g_coin.credits[0];
            break;
        }
        break;
    case 5:
        n = g_system_settings & 0x1F;
        switch (n) {
        case 0:
        case 1:
        case 2:
            g_coin.credits[0] += g_coin.coins[0] * (n + 1);
            g_coin.coins[0] = 0;
            g_coin.credits[1] = g_coin.credits[0];
            break;
        case 3:
            if (g_coin.coins[0] > 18) {
                g_coin.coins[0] = 18;
            }
            g_coin.credits[0] = g_coin.coins[0] / 2;
            g_coin.credits[1] = g_coin.credits[0];
            break;
        }
        break;
    default:
        switch (g_system_settings & 0x1F) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            g_coin.credits[0] += g_coin.coins[0] * ((g_system_settings & 0x1F) + 1);
            g_coin.coins[0] = 0;
            g_coin.credits[1] = g_coin.credits[0];
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            k = (g_system_settings & 0x1F) - 7;
            if (k * 9 < g_coin.coins[0]) {
                g_coin.coins[0] = k * 9;
            }
            g_coin.credits[0] = g_coin.coins[0] / k;
            g_coin.credits[1] = g_coin.credits[0];
            break;
        case 17:
            break;
        }
        break;
    }
}

void func_8001FAC4(s32 arg0, s32 arg1) {
    g_coin.flags |= arg1;
    ZnCoinOutClear2(arg0);
}

void func_8001FAF0(s32 arg0, s32 arg1, s32 arg2) {
    s32 mode = g_system_settings & 0x1F;
    CoinState *p;

    switch (mode) {
    case 0:
    case 1:
        p = (CoinState *)((u8 *)&g_coin + arg0);
        if (p->credits[0] + (mode + 1) >= 10) {
            g_coin.flags |= arg2;
            ZnCoinOutClear2(arg1);
        }
        break;
    case 2:
        p = (CoinState *)((u8 *)&g_coin + arg0);
        if (p->credits[0] >= 9) {
            g_coin.flags |= arg2;
            ZnCoinOutClear2(arg1);
        }
        break;
    default:
        return;
    }
    if (p->credits[0] >= 10) {
        p->credits[0] = 9;
    }
}

void func_8001FBC4(s32 arg0, s32 arg1, s32 arg2) {
    s32 mode = g_system_settings & 0x1F;
    CoinState *p;

    switch (mode) {
    case 0:
    case 1:
    case 2:
        p = (CoinState *)((u8 *)&g_coin + arg0);
        if (p->credits[0] + (mode + 1) >= 10) {
            g_coin.flags |= arg2;
            ZnCoinOutClear2(arg1);
        }
        break;
    case 3:
        p = (CoinState *)((u8 *)&g_coin + arg0);
        if (p->credits[0] >= 9) {
            g_coin.flags |= arg2;
            ZnCoinOutClear2(arg1);
        }
        break;
    default:
        return;
    }
    if (p->credits[0] >= 10) {
        p->credits[0] = 9;
    }
}

void func_8001FC98(s32 arg0, s32 arg1, s32 arg2) {
    CoinState *p;

    switch (g_system_settings & 0x1F) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        p = (CoinState *)((u8 *)&g_coin + arg0);
        if (p->credits[0] + ((g_system_settings & 0x1F) + 1) >= 10) {
            g_coin.flags |= arg2;
            ZnCoinOutClear2(arg1);
        }
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        p = (CoinState *)((u8 *)&g_coin + arg0);
        if (p->credits[0] >= 9) {
            g_coin.flags |= arg2;
            ZnCoinOutClear2(arg1);
        }
        break;
    case 17:
        return;
    default:
        return;
    }
    if (p->credits[0] >= 10) {
        p->credits[0] = 9;
    }
}

void func_8001FD80(s32 arg0, s32 arg1, s32 arg2) {
    switch (g_sys.region) {
    case 4:
        func_8001FAF0(arg0, arg1, arg2);
        break;
    case 5:
        func_8001FBC4(arg0, arg1, arg2);
        break;
    case 3:
    default:
        func_8001FC98(arg0, arg1, arg2);
        break;
    }
}

void func_8001FDEC(void) {
    g_coin.flags |= 3;
    ZnCoinOutClear2(2);
    ZnCoinOutClear2(0x20);
}

void func_8001FE24(void) {
    s32 mode = g_system_settings & 0x1F;
    CoinState *p;

    switch (mode) {
    case 0:
    case 1:
        p = &g_coin;
        if (p->credits[0] + (mode + 1) >= 10) {
            g_coin.flags |= 3;
            ZnCoinOutClear2(2);
            ZnCoinOutClear2(0x20);
        }
        break;
    case 2:
        p = &g_coin;
        if (p->credits[0] >= 9) {
            g_coin.flags |= 3;
            ZnCoinOutClear2(2);
            ZnCoinOutClear2(0x20);
        }
        break;
    default:
        return;
    }
    if (p->credits[0] >= 10) {
        p->credits[0] = 9;
    }
}

void func_8001FEF8(void) {
    s32 mode = g_system_settings & 0x1F;
    CoinState *p;

    switch (mode) {
    case 0:
    case 1:
    case 2:
        p = &g_coin;
        if (p->credits[0] + (mode + 1) >= 10) {
            g_coin.flags |= 3;
            ZnCoinOutClear2(2);
            ZnCoinOutClear2(0x20);
        }
        break;
    case 3:
        p = &g_coin;
        if (p->credits[0] >= 9) {
            g_coin.flags |= 3;
            ZnCoinOutClear2(2);
            ZnCoinOutClear2(0x20);
        }
        break;
    default:
        return;
    }
    if (p->credits[0] >= 10) {
        p->credits[0] = 9;
    }
}

void func_8001FFCC(void) {
    CoinState *p;

    switch (g_system_settings & 0x1F) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        p = &g_coin;
        if (p->credits[0] + ((g_system_settings & 0x1F) + 1) >= 10) {
            g_coin.flags |= 3;
            ZnCoinOutClear2(2);
            ZnCoinOutClear2(0x20);
        }
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        p = &g_coin;
        if (p->credits[0] >= 9) {
            g_coin.flags |= 3;
            ZnCoinOutClear2(2);
            ZnCoinOutClear2(0x20);
        }
        break;
    case 17:
        return;
    default:
        return;
    }
    if (p->credits[0] >= 10) {
        p->credits[0] = 9;
    }
}

void func_800200B4(s32 arg0) {
    switch (g_sys.region) {
    case 4:
        func_8001FE24();
        break;
    case 5:
        func_8001FEF8();
        break;
    case 0:
    default:
        func_8001FFCC();
        break;
    }
}

void func_80020120(s32 mask, s32 id) {
    s32 buttons;
    s32 other;

    buttons = ZnSystemRead();
    other = mask != 1;
    if ((g_system_settings & 0x1F) != 17) {
        switch (g_coin.state.p[id]) {
        case 0:
            if ((buttons & mask) == mask) {
                g_coin.state.p[id] = 1;
                g_coin.timer.p[other] = 50;
            }
            break;
        case 1:
            if (!(buttons & mask)) {
                g_coin.state.p[id] = 0;
                Sound_Play(0, 7, -1);
                g_coin.coin_counter++;
                g_coin.unk_0A++;
                if (g_coin.coins[id] < 0xFF) {
                    g_coin.coins[id]++;
                }
            } else if (--g_coin.timer.p[other] == 0) {
                g_coin.state.p[other]++;
            }
            break;
        case 2:
            if (!(buttons & mask)) {
                g_coin.state.p[other] = 0;
            }
            break;
        }
    } else {
        switch (g_coin.state.p[id]) {
        case 0:
            if ((buttons & mask) == mask) {
                g_coin.state.p[id] = 1;
            }
            break;
        case 1:
            if (!(buttons & mask)) {
                g_coin.state.p[id] = 0;
                Sound_Play(0, 7, -1);
            }
            break;
        }
    }
}

void func_800202C4(s32 mask, s32 id) {
    s32 buttons;
    s32 other;

    buttons = ZnSystemRead();
    other = mask != 1;
    if ((g_system_settings & 0x1F) != 17) {
        switch (g_coin.state.p[other]) {
        case 0:
            if ((buttons & mask) == mask) {
                g_coin.state.p[other] = 1;
                g_coin.timer.p[other] = 50;
            }
            break;
        case 1:
            if (!(buttons & mask)) {
                g_coin.state.p[other] = 0;
                Sound_Play(0, 7, -1);
                g_coin.coin_counter++;
                g_coin.unk_0A++;
                if (g_coin.coins[0] < 0xFF) {
                    g_coin.coins[0]++;
                }
            } else if (--g_coin.timer.p[other] == 0) {
                g_coin.state.p[other]++;
            }
            break;
        case 2:
            if (!(buttons & mask)) {
                g_coin.state.p[other] = 0;
            }
            break;
        }
    } else {
        switch (g_coin.state.p[other]) {
        case 0:
            if ((buttons & mask) == mask) {
                g_coin.state.p[other] = 1;
            }
            break;
        case 1:
            if (!(buttons & mask)) {
                g_coin.state.p[other] = 0;
                Sound_Play(0, 7, -1);
            }
            break;
        }
    }
}

void func_80020454(s32 both) {
    switch (g_system_settings & 0x1F) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        if (both) {
            if (g_coin.credits[0] < 9) {
                g_coin.credits[0]++;
            }
            if (g_coin.credits[1] < 9) {
                g_coin.credits[1]++;
            }
        } else {
            if (g_coin.credits[0] < 9) {
                g_coin.credits[0]++;
            }
        }
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        if (both) {
            if (g_coin.credits[0] < 9) {
                g_coin.coins[0] += ((s16)g_system_settings & 0x1F) - 7;
            }
            if (g_coin.credits[1] < 9) {
                g_coin.coins[1] += ((s16)g_system_settings & 0x1F) - 7;
            }
        } else {
            if (g_coin.credits[0] < 9) {
                g_coin.coins[0] += ((s16)g_system_settings & 0x1F) - 7;
            }
        }
        break;
    case 17:
        break;
    }
}

void func_8002058C(s32 arg0) {
    switch (g_system_settings & 0x1F) {
    case 0:
    case 1:
        if (arg0 != 0) {
            if (g_coin.credits[0] < 9) {
                g_coin.credits[0]++;
            }
            if (g_coin.credits[1] < 9) {
                g_coin.credits[1]++;
            }
        } else if (g_coin.credits[0] < 9) {
            g_coin.credits[0]++;
        }
        break;
    case 2:
        if (arg0 != 0) {
            if (g_coin.credits[0] < 9) {
                g_coin.coins[0] += 2;
            }
            if (g_coin.credits[1] < 9) {
                g_coin.coins[1] += 2;
            }
        } else if (g_coin.credits[0] < 9) {
            g_coin.coins[0] += 2;
        }
        break;
    }
}

void func_800206A4(s32 arg0) {
    switch (g_system_settings & 0x1F) {
    case 0:
    case 1:
    case 2:
        if (arg0 != 0) {
            if (g_coin.credits[0] < 9) {
                g_coin.credits[0]++;
            }
            if (g_coin.credits[1] < 9) {
                g_coin.credits[1]++;
            }
        } else if (g_coin.credits[0] < 9) {
            g_coin.credits[0]++;
        }
        break;
    case 3:
        if (arg0 != 0) {
            if (g_coin.credits[0] < 9) {
                g_coin.coins[0] += 2;
            }
            if (g_coin.credits[1] < 9) {
                g_coin.coins[1] += 2;
            }
        } else if (g_coin.credits[0] < 9) {
            g_coin.coins[0] += 2;
        }
        break;
    }
}

void func_800207BC(s32 arg0) {
    s32 buttons = ZnSystemRead();
    CoinState *cs = &g_coin;

    switch (cs->unk_01) {
    case 0:
        if (buttons & 0x20) {
            cs->unk_01 = 1;
        }
        break;
    case 1:
        if (!(buttons & 0x20)) {
            cs->unk_01 = 0;
            Sound_Play(0, 7, -1);
            if ((g_system_settings & 0x1F) != 17) {
                cs->service_counter++;
                switch (g_sys.region) {
                case 4:
                    func_8002058C(arg0);
                    break;
                case 5:
                    func_800206A4(arg0);
                    break;
                case 0:
                default:
                    func_80020454(arg0);
                    break;
                }
            }
        }
        break;
    }
}

void func_800208C0(s32 arg0) {
    switch (g_system_settings & 0x1F) {
    case 0:
    case 1: {

        g_coin.credits[arg0]--;
        break;
    }
    case 2: {
        u8 val = g_coin.coins[arg0];

        g_coin.credits[arg0]--;
        if (val >= 2) {
            g_coin.coins[arg0] = val - 2;
        }
        break;
    }
    }
}

void func_80020940(s32 arg0) {
    switch (g_system_settings & 0x1F) {
    case 0:
    case 1:
    case 2: {

        g_coin.credits[arg0]--;
        break;
    }
    case 3: {
        u8 val = g_coin.coins[arg0];

        g_coin.credits[arg0]--;
        if (val >= 2) {
            g_coin.coins[arg0] = val - 2;
        }
        break;
    }
    }
}

void Coin_UseCredit(s32 player, s32 pool) {
    switch (g_sys.region) {
    case 4:
        switch (g_system_settings & 0x1F) {
        case 0:
        case 1:
            g_coin.credits[pool]--;
            break;
        case 2:
            g_coin.credits[pool]--;
            if (g_coin.coins[pool] >= 2) {
                g_coin.coins[pool] -= 2;
            }
            break;
        }
        break;
    case 5:
        switch (g_system_settings & 0x1F) {
        case 0:
        case 1:
        case 2:
            g_coin.credits[pool]--;
            break;
        case 3:
            g_coin.credits[pool]--;
            if (g_coin.coins[pool] >= 2) {
                g_coin.coins[pool] -= 2;
            }
            break;
        }
        break;
    default:
        switch (g_system_settings & 0x1F) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            g_coin.credits[pool]--;
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            g_coin.credits[pool]--;
            if (g_coin.coins[pool] >= (g_system_settings & 0x1F) - 7) {
                g_coin.coins[pool] -= ((s16)g_system_settings & 0x1F) - 7;
            }
            break;
        case 17:
            break;
        }
        break;
    }
}

void Coin_SaveCounters(void) {
    u32 i;
    s32 *buf;

    g_sys.eeprom_busy = 1;
    buf = (s32 *)HW_PTR(0x1F800200);
    buf[0] = buf[1] = g_coin.coin_counter;
    for (i = 0; i < 10; i++) {
        if (ZnEepromWrite(buf, 8, 0x10) == 8) {
            break;
        }
    }
    buf[0] = buf[1] = g_coin.service_counter;
    for (i = 0; i < 10; i++) {
        if (ZnEepromWrite(buf, 8, 0x18) == 8) {
            break;
        }
    }
    buf[0] = buf[1] = g_coin.freeplay_counter;
    for (i = 0; i < 10; i++) {
        if (ZnEepromWrite(buf, 8, 0x20) == 8) {
            break;
        }
    }
    g_sys.eeprom_busy = 0;
}

void func_80020C38(void) {
    u32 i;
    s32 *buf;
    s32 v;

    g_sys.eeprom_busy = 1;
    v = g_random_seed + g_frame_count + g_play_time;
    buf = (s32 *)HW_PTR(0x1F800000);
    buf[1] = v;
    buf[0] = v;
    for (i = 0; i < 10; i++) {
        if (ZnEepromWrite(buf, 8, 0x30) == 8) {
            break;
        }
    }
    g_sys.eeprom_busy = 0;
}

void func_80020CD8(void) {
    CoinState *cs = &g_coin;

    switch (cs->unk_08) {
    case 0:
        if ((u16)cs->unk_0A != 0) {
            cs->unk_08 = 1;
            cs->unk_09 = 0x20;
            ZnCoinOutSet(1);
        }
        break;
    case 1:
        if (--cs->unk_09 == 0) {
            cs->unk_09 = 0x20;
            cs->unk_08++;
            ZnCoinOutClear(1);
            cs->unk_0A--;
        }
        break;
    case 2:
        if (--cs->unk_09 == 0) {
            cs->unk_08 = 0;
        }
        break;
    }
}
