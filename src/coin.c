#include "game.h"

void ZnCoinOutSet2(s32 bits);
void ZnCoinOutClear2(s32 bits);
s32 ZnEepromWrite(void *buf, s32 size, s32 offset);
extern u16 g_frame_count;
extern s32 g_play_time;
void ZnCoinOutSet(u8 bits);
void ZnCoinOutClear(u8 bits);

void Coin_UnlockIfRoom(s32 mask, s32 out, s32 slot, s32 flag);
void Coin_UnlockIfRoomShared(s32 mask, s32 out, s32 slot, s32 flag);
void Coin_AddCredits(s32 player);
void Coin_AddCreditsShared(s32 player);
void Coin_LockIfFull(s32 player, s32 out, s32 flag);
void Coin_LockIfFullShared(s32 player);
void Coin_ReadSwitch(s32 mask, s32 id);
void Coin_ReadSwitchShared(s32 mask, s32 id);
void Coin_ReadService(s32 both);
void Coin_UpdateMeter(void);

void Coin_Update(void) {
    ZnSystemRead();
    Coin_UpdateMeter();
    if (g_sys.test_mode == 1) {
        return;
    }
    switch ((g_system_settings >> 8) & 3) {
    case 1:
        Coin_ReadService(1);
        if (!(g_coin.flags & 1)) {
            Coin_ReadSwitch(1, 0);
        } else {
            Coin_UnlockIfRoom(1, 2, 0, 1);
        }
        Coin_AddCredits(0);
        Coin_LockIfFull(0, 2, 1);
        if (!(g_coin.flags & 2)) {
            Coin_ReadSwitch(2, 1);
        } else {
            Coin_UnlockIfRoom(2, 0x20, 1, 2);
        }
        Coin_AddCredits(1);
        Coin_LockIfFull(1, 0x20, 2);
        break;
    case 0:
        Coin_ReadService(0);
        if (!(g_coin.flags & 3)) {
            Coin_ReadSwitchShared(1, 0);
        } else {
            Coin_UnlockIfRoomShared(1, 2, 0, 1);
        }
        Coin_AddCreditsShared(0);
        Coin_LockIfFullShared(0);
        if (!(g_coin.flags & 3)) {
            Coin_ReadSwitchShared(2, 0);
        } else {
            Coin_UnlockIfRoomShared(2, 2, 0, 1);
        }
        Coin_AddCreditsShared(0);
        Coin_LockIfFullShared(0);
        break;
    case 2:
        Coin_ReadService(0);
        if (!(g_coin.flags & 1)) {
            Coin_ReadSwitch(1, 0);
        } else {
            Coin_UnlockIfRoom(1, 2, 0, 1);
        }
        Coin_AddCreditsShared(0);
        Coin_LockIfFull(0, 2, 1);
        break;
    }
}

void Coin_Unlock(s32 mask, s32 out, s32 slot, s32 flag) {
    g_coin.flags ^= flag;
    ZnCoinOutSet2(out);
}

void Coin_UnlockIfRoomHispanic(s32 mask, s32 out, s32 slot, s32 flag) {
    s32 mode = g_system_settings & 0x1F;

    switch (mode) {
    case 0:
    case 1:
        if (g_coin.credits[slot] + (mode + 1) < 10) {
            g_coin.flags ^= flag;
            ZnCoinOutSet2(out);
        }
        break;
    case 2:
        if (g_coin.credits[slot] < 9) {
            g_coin.flags ^= flag;
            ZnCoinOutSet2(out);
        }
        break;
    }
    Coin_ReadSwitch(mask, slot);
}

void Coin_UnlockIfRoomBrazil(s32 mask, s32 out, s32 slot, s32 flag) {
    s32 mode = g_system_settings & 0x1F;

    switch (mode) {
    case 0:
    case 1:
    case 2:
        if (g_coin.credits[slot] + (mode + 1) < 10) {
            g_coin.flags ^= flag;
            ZnCoinOutSet2(out);
        }
        break;
    case 3:
        if (g_coin.credits[slot] < 9) {
            g_coin.flags ^= flag;
            ZnCoinOutSet2(out);
        }
        break;
    }
    Coin_ReadSwitch(mask, slot);
}

void Coin_UnlockIfRoomDefault(s32 mask, s32 out, s32 slot, s32 flag) {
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
        if (g_coin.credits[slot] + ((g_system_settings & 0x1F) + 1) < 10) {
            g_coin.flags ^= flag;
            ZnCoinOutSet2(out);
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
        if (g_coin.credits[slot] < 9) {
            g_coin.flags ^= flag;
            ZnCoinOutSet2(out);
        }
        break;
    case 17:
        break;
    }
    Coin_ReadSwitch(mask, slot);
}

void Coin_UnlockIfRoom(s32 mask, s32 out, s32 slot, s32 flag) {
    s32 n;

    switch (g_sys.region) {
    case 4:
        n = g_system_settings & 0x1F;
        switch (n) {
        case 0:
        case 1:
            if (g_coin.credits[slot] + (n + 1) < 10) {
                g_coin.flags ^= flag;
                ZnCoinOutSet2(out);
            }
            break;
        case 2:
            if (g_coin.credits[slot] < 9) {
                g_coin.flags ^= flag;
                ZnCoinOutSet2(out);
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
            if (g_coin.credits[slot] + (n + 1) < 10) {
                g_coin.flags ^= flag;
                ZnCoinOutSet2(out);
            }
            break;
        case 3:
            if (g_coin.credits[slot] < 9) {
                g_coin.flags ^= flag;
                ZnCoinOutSet2(out);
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
            if (g_coin.credits[slot] + ((g_system_settings & 0x1F) + 1) < 10) {
                g_coin.flags ^= flag;
                ZnCoinOutSet2(out);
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
            if (g_coin.credits[slot] < 9) {
                g_coin.flags ^= flag;
                ZnCoinOutSet2(out);
            }
            break;
        case 17:
            break;
        }
        break;
    }
    Coin_ReadSwitch(mask, slot);
}

void Coin_UnlockShared(void) {
    g_coin.flags ^= 3;
    ZnCoinOutSet2(2);
    ZnCoinOutSet2(0x20);
}

void Coin_UnlockIfRoomSharedHispanic(s32 mask, s32 out, s32 slot) {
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
    Coin_ReadSwitchShared(mask, slot);
}

void Coin_UnlockIfRoomSharedBrazil(s32 mask, s32 out, s32 slot) {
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
    Coin_ReadSwitchShared(mask, slot);
}

void Coin_UnlockIfRoomSharedDefault(s32 mask, s32 out, s32 slot) {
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
    Coin_ReadSwitchShared(mask, slot);
}

void Coin_UnlockIfRoomShared(s32 mask, s32 out, s32 slot, s32 flag) {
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
    Coin_ReadSwitchShared(mask, slot);
}

void Coin_AddCreditsHispanic(s32 player) {
    s32 mode = g_system_settings & 0x1F;

    switch (mode) {
    case 0:
    case 1: {
        u8 n = g_coin.coins[player] * (mode + 1);

        g_coin.coins[player] = 0;
        g_coin.credits[player] += n;
        break;
    }
    case 2: {

        if (g_coin.coins[player] > 18) {
            g_coin.coins[player] = 18;
        }
        g_coin.credits[player] = g_coin.coins[player] >> 1;
        break;
    }
    }
}

void Coin_AddCreditsBrazil(s32 player) {
    s32 mode = g_system_settings & 0x1F;

    switch (mode) {
    case 0:
    case 1:
    case 2: {
        u8 n = g_coin.coins[player] * (mode + 1);

        g_coin.coins[player] = 0;
        g_coin.credits[player] += n;
        break;
    }
    case 3: {

        if (g_coin.coins[player] > 18) {
            g_coin.coins[player] = 18;
        }
        g_coin.credits[player] = g_coin.coins[player] >> 1;
        break;
    }
    }
}

void Coin_AddCredits(s32 player) {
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

void Coin_AddCreditsSharedHispanic(void) {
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

void Coin_AddCreditsSharedBrazil(void) {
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

void Coin_AddCreditsShared(s32 player) {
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

void Coin_Lock(s32 out, s32 flag) {
    g_coin.flags |= flag;
    ZnCoinOutClear2(out);
}

void Coin_LockIfFullHispanic(s32 player, s32 out, s32 flag) {
    s32 mode = g_system_settings & 0x1F;
    CoinState *p;

    switch (mode) {
    case 0:
    case 1:
        p = (CoinState *)((u8 *)&g_coin + player);
        if (p->credits[0] + (mode + 1) >= 10) {
            g_coin.flags |= flag;
            ZnCoinOutClear2(out);
        }
        break;
    case 2:
        p = (CoinState *)((u8 *)&g_coin + player);
        if (p->credits[0] >= 9) {
            g_coin.flags |= flag;
            ZnCoinOutClear2(out);
        }
        break;
    default:
        return;
    }
    if (p->credits[0] >= 10) {
        p->credits[0] = 9;
    }
}

void Coin_LockIfFullBrazil(s32 player, s32 out, s32 flag) {
    s32 mode = g_system_settings & 0x1F;
    CoinState *p;

    switch (mode) {
    case 0:
    case 1:
    case 2:
        p = (CoinState *)((u8 *)&g_coin + player);
        if (p->credits[0] + (mode + 1) >= 10) {
            g_coin.flags |= flag;
            ZnCoinOutClear2(out);
        }
        break;
    case 3:
        p = (CoinState *)((u8 *)&g_coin + player);
        if (p->credits[0] >= 9) {
            g_coin.flags |= flag;
            ZnCoinOutClear2(out);
        }
        break;
    default:
        return;
    }
    if (p->credits[0] >= 10) {
        p->credits[0] = 9;
    }
}

void Coin_LockIfFullDefault(s32 player, s32 out, s32 flag) {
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
        p = (CoinState *)((u8 *)&g_coin + player);
        if (p->credits[0] + ((g_system_settings & 0x1F) + 1) >= 10) {
            g_coin.flags |= flag;
            ZnCoinOutClear2(out);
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
        p = (CoinState *)((u8 *)&g_coin + player);
        if (p->credits[0] >= 9) {
            g_coin.flags |= flag;
            ZnCoinOutClear2(out);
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

void Coin_LockIfFull(s32 player, s32 out, s32 flag) {
    switch (g_sys.region) {
    case 4:
        Coin_LockIfFullHispanic(player, out, flag);
        break;
    case 5:
        Coin_LockIfFullBrazil(player, out, flag);
        break;
    case 3:
    default:
        Coin_LockIfFullDefault(player, out, flag);
        break;
    }
}

void Coin_LockShared(void) {
    g_coin.flags |= 3;
    ZnCoinOutClear2(2);
    ZnCoinOutClear2(0x20);
}

void Coin_LockIfFullSharedHispanic(void) {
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

void Coin_LockIfFullSharedBrazil(void) {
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

void Coin_LockIfFullSharedDefault(void) {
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

void Coin_LockIfFullShared(s32 player) {
    switch (g_sys.region) {
    case 4:
        Coin_LockIfFullSharedHispanic();
        break;
    case 5:
        Coin_LockIfFullSharedBrazil();
        break;
    case 0:
    default:
        Coin_LockIfFullSharedDefault();
        break;
    }
}

void Coin_ReadSwitch(s32 mask, s32 id) {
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
                g_coin.meter_pending++;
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

void Coin_ReadSwitchShared(s32 mask, s32 id) {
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
                g_coin.meter_pending++;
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

void Coin_AddServiceCreditDefault(s32 both) {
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

void Coin_AddServiceCreditHispanic(s32 both) {
    switch (g_system_settings & 0x1F) {
    case 0:
    case 1:
        if (both != 0) {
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
        if (both != 0) {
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

void Coin_AddServiceCreditBrazil(s32 both) {
    switch (g_system_settings & 0x1F) {
    case 0:
    case 1:
    case 2:
        if (both != 0) {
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
        if (both != 0) {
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

void Coin_ReadService(s32 both) {
    s32 buttons = ZnSystemRead();
    CoinState *cs = &g_coin;

    switch (cs->service_state) {
    case 0:
        if (buttons & 0x20) {
            cs->service_state = 1;
        }
        break;
    case 1:
        if (!(buttons & 0x20)) {
            cs->service_state = 0;
            Sound_Play(0, 7, -1);
            if ((g_system_settings & 0x1F) != 17) {
                cs->service_counter++;
                switch (g_sys.region) {
                case 4:
                    Coin_AddServiceCreditHispanic(both);
                    break;
                case 5:
                    Coin_AddServiceCreditBrazil(both);
                    break;
                case 0:
                default:
                    Coin_AddServiceCreditDefault(both);
                    break;
                }
            }
        }
        break;
    }
}

void Coin_UseCreditHispanic(s32 player) {
    switch (g_system_settings & 0x1F) {
    case 0:
    case 1: {

        g_coin.credits[player]--;
        break;
    }
    case 2: {
        u8 val = g_coin.coins[player];

        g_coin.credits[player]--;
        if (val >= 2) {
            g_coin.coins[player] = val - 2;
        }
        break;
    }
    }
}

void Coin_UseCreditBrazil(s32 player) {
    switch (g_system_settings & 0x1F) {
    case 0:
    case 1:
    case 2: {

        g_coin.credits[player]--;
        break;
    }
    case 3: {
        u8 val = g_coin.coins[player];

        g_coin.credits[player]--;
        if (val >= 2) {
            g_coin.coins[player] = val - 2;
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

void Rng_SaveSeed(void) {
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

void Coin_UpdateMeter(void) {
    CoinState *cs = &g_coin;

    switch (cs->meter_state) {
    case 0:
        if ((u16)cs->meter_pending != 0) {
            cs->meter_state = 1;
            cs->meter_timer = 0x20;
            ZnCoinOutSet(1);
        }
        break;
    case 1:
        if (--cs->meter_timer == 0) {
            cs->meter_timer = 0x20;
            cs->meter_state++;
            ZnCoinOutClear(1);
            cs->meter_pending--;
        }
        break;
    case 2:
        if (--cs->meter_timer == 0) {
            cs->meter_state = 0;
        }
        break;
    }
}
