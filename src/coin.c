#include "game.h"

void func_8006DD60(s32 arg0);
void func_8006DD90(s32 arg0);
extern s32 D_80172388;
extern s32 D_8017238C;
extern s32 D_80172390;
s32 func_8006DA14(void *buf, s32 size, s32 offset);
extern u16 D_8017976C;
extern s32 D_801C42A8;
void func_8006DCFC(u8 bits);
void func_8006DD2C(u8 bits);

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
    func_8006DCC8();
    func_80020CD8();
    if (D_801C0068.unk_02 == 1) {
        return;
    }
    switch ((D_801859F0 >> 8) & 3) {
    case 1:
        func_800207BC(1);
        if (!(D_80172378.flags & 1)) {
            func_80020120(1, 0);
        } else {
            func_8001EDD8(1, 2, 0, 1);
        }
        func_8001F5C0(0);
        func_8001FD80(0, 2, 1);
        if (!(D_80172378.flags & 2)) {
            func_80020120(2, 1);
        } else {
            func_8001EDD8(2, 0x20, 1, 2);
        }
        func_8001F5C0(1);
        func_8001FD80(1, 0x20, 2);
        break;
    case 0:
        func_800207BC(0);
        if (!(D_80172378.flags & 3)) {
            func_800202C4(1, 0);
        } else {
            func_8001F2A8(1, 2, 0, 1);
        }
        func_8001F8D0(0);
        func_800200B4(0);
        if (!(D_80172378.flags & 3)) {
            func_800202C4(2, 0);
        } else {
            func_8001F2A8(2, 2, 0, 1);
        }
        func_8001F8D0(0);
        func_800200B4(0);
        break;
    case 2:
        func_800207BC(0);
        if (!(D_80172378.flags & 1)) {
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
    D_80172378.flags ^= arg3;
    func_8006DD60(arg1);
}

void func_8001EB30(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 mode = D_801859F0 & 0x1F;

    switch (mode) {
    case 0:
    case 1:
        if (D_80172378.credits[arg2] + (mode + 1) < 10) {
            D_80172378.flags ^= arg3;
            func_8006DD60(arg1);
        }
        break;
    case 2:
        if (D_80172378.credits[arg2] < 9) {
            D_80172378.flags ^= arg3;
            func_8006DD60(arg1);
        }
        break;
    }
    func_80020120(arg0, arg2);
}

void func_8001EC0C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 mode = D_801859F0 & 0x1F;

    switch (mode) {
    case 0:
    case 1:
    case 2:
        if (D_80172378.credits[arg2] + (mode + 1) < 10) {
            D_80172378.flags ^= arg3;
            func_8006DD60(arg1);
        }
        break;
    case 3:
        if (D_80172378.credits[arg2] < 9) {
            D_80172378.flags ^= arg3;
            func_8006DD60(arg1);
        }
        break;
    }
    func_80020120(arg0, arg2);
}

void func_8001ECE8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    switch (D_801859F0 & 0x1F) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        if (D_80172378.credits[arg2] + ((D_801859F0 & 0x1F) + 1) < 10) {
            D_80172378.flags ^= arg3;
            func_8006DD60(arg1);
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
        if (D_80172378.credits[arg2] < 9) {
            D_80172378.flags ^= arg3;
            func_8006DD60(arg1);
        }
        break;
    case 17:
        break;
    }
    func_80020120(arg0, arg2);
}

void func_8001EDD8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 n;

    switch (D_801C0068.region) {
    case 4:
        n = D_801859F0 & 0x1F;
        switch (n) {
        case 0:
        case 1:
            if (D_80172378.credits[arg2] + (n + 1) < 10) {
                D_80172378.flags ^= arg3;
                func_8006DD60(arg1);
            }
            break;
        case 2:
            if (D_80172378.credits[arg2] < 9) {
                D_80172378.flags ^= arg3;
                func_8006DD60(arg1);
            }
            break;
        }
        break;
    case 5:
        n = D_801859F0 & 0x1F;
        switch (n) {
        case 0:
        case 1:
        case 2:
            if (D_80172378.credits[arg2] + (n + 1) < 10) {
                D_80172378.flags ^= arg3;
                func_8006DD60(arg1);
            }
            break;
        case 3:
            if (D_80172378.credits[arg2] < 9) {
                D_80172378.flags ^= arg3;
                func_8006DD60(arg1);
            }
            break;
        }
        break;
    case 0:
    default:
        switch (D_801859F0 & 0x1F) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            if (D_80172378.credits[arg2] + ((D_801859F0 & 0x1F) + 1) < 10) {
                D_80172378.flags ^= arg3;
                func_8006DD60(arg1);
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
            if (D_80172378.credits[arg2] < 9) {
                D_80172378.flags ^= arg3;
                func_8006DD60(arg1);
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
    D_80172378.flags ^= 3;
    func_8006DD60(2);
    func_8006DD60(0x20);
}

void func_8001F004(s32 arg0, s32 arg1, s32 arg2) {
    s32 mode = D_801859F0 & 0x1F;
    s32 n;

    switch (mode) {
    case 0:
    case 1:
        n = D_80172378.credits[0] + 1;
        if (n + mode < 10) {
            D_80172378.flags ^= 3;
            func_8006DD60(2);
            func_8006DD60(0x20);
        }
        break;
    case 2:
        if (D_80172378.credits[0] < 9) {
            D_80172378.flags ^= 3;
            func_8006DD60(2);
            func_8006DD60(0x20);
        }
        break;
    }
    func_800202C4(arg0, arg2);
}

void func_8001F0E0(s32 arg0, s32 arg1, s32 arg2) {
    s32 mode = D_801859F0 & 0x1F;
    s32 n;

    switch (mode) {
    case 0:
    case 1:
    case 2:
        n = D_80172378.credits[0] + 1;
        if (n + mode < 10) {
            D_80172378.flags ^= 3;
            func_8006DD60(2);
            func_8006DD60(0x20);
        }
        break;
    case 3:
        if (D_80172378.credits[0] < 9) {
            D_80172378.flags ^= 3;
            func_8006DD60(2);
            func_8006DD60(0x20);
        }
        break;
    }
    func_800202C4(arg0, arg2);
}

void func_8001F1BC(s32 arg0, s32 arg1, s32 arg2) {
    switch (D_801859F0 & 0x1F) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        if (D_80172378.credits[0] + ((D_801859F0 & 0x1F) + 1) < 10) {
            D_80172378.flags ^= 3;
            func_8006DD60(2);
            func_8006DD60(0x20);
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
        if (D_80172378.credits[0] < 9) {
            D_80172378.flags ^= 3;
            func_8006DD60(2);
            func_8006DD60(0x20);
        }
        break;
    case 17:
        break;
    }
    func_800202C4(arg0, arg2);
}

void func_8001F2A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 n;

    switch (D_801C0068.region) {
    case 4:
        n = D_801859F0 & 0x1F;
        switch (n) {
        case 0:
        case 1:
            if (D_80172378.credits[0] + (n + 1) < 10) {
                D_80172378.flags ^= 3;
                func_8006DD60(2);
                func_8006DD60(0x20);
            }
            break;
        case 2:
            if (D_80172378.credits[0] < 9) {
                D_80172378.flags ^= 3;
                func_8006DD60(2);
                func_8006DD60(0x20);
            }
            break;
        }
        break;
    case 5:
        n = D_801859F0 & 0x1F;
        switch (n) {
        case 0:
        case 1:
        case 2:
            if (D_80172378.credits[0] + (n + 1) < 10) {
                D_80172378.flags ^= 3;
                func_8006DD60(2);
                func_8006DD60(0x20);
            }
            break;
        case 3:
            if (D_80172378.credits[0] < 9) {
                D_80172378.flags ^= 3;
                func_8006DD60(2);
                func_8006DD60(0x20);
            }
            break;
        }
        break;
    case 0:
    default:
        switch (D_801859F0 & 0x1F) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            if (D_80172378.credits[0] + ((D_801859F0 & 0x1F) + 1) < 10) {
                D_80172378.flags ^= 3;
                func_8006DD60(2);
                func_8006DD60(0x20);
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
            if (D_80172378.credits[0] < 9) {
                D_80172378.flags ^= 3;
                func_8006DD60(2);
                func_8006DD60(0x20);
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
    s32 mode = D_801859F0 & 0x1F;

    switch (mode) {
    case 0:
    case 1: {
        u8 n = D_80172378.coins[arg0] * (mode + 1);

        D_80172378.coins[arg0] = 0;
        D_80172378.credits[arg0] += n;
        break;
    }
    case 2: {

        if (D_80172378.coins[arg0] > 18) {
            D_80172378.coins[arg0] = 18;
        }
        D_80172378.credits[arg0] = D_80172378.coins[arg0] >> 1;
        break;
    }
    }
}

void func_8001F528(s32 arg0) {
    s32 mode = D_801859F0 & 0x1F;

    switch (mode) {
    case 0:
    case 1:
    case 2: {
        u8 n = D_80172378.coins[arg0] * (mode + 1);

        D_80172378.coins[arg0] = 0;
        D_80172378.credits[arg0] += n;
        break;
    }
    case 3: {

        if (D_80172378.coins[arg0] > 18) {
            D_80172378.coins[arg0] = 18;
        }
        D_80172378.credits[arg0] = D_80172378.coins[arg0] >> 1;
        break;
    }
    }
}

void func_8001F5C0(s32 player) {
    s32 n;

    switch (D_801C0068.region) {
    case 4:
        n = D_801859F0 & 0x1F;
        switch (n) {
        case 0:
        case 1:
            D_80172378.credits[player] += D_80172378.coins[player] * (n + 1);
            D_80172378.coins[player] = 0;
            break;
        case 2:
            if (D_80172378.coins[player] > 18) {
                D_80172378.coins[player] = 18;
            }
            D_80172378.credits[player] = D_80172378.coins[player] >> 1;
            break;
        }
        break;
    case 5:
        n = D_801859F0 & 0x1F;
        switch (n) {
        case 0:
        case 1:
        case 2:
            D_80172378.credits[player] += D_80172378.coins[player] * (n + 1);
            D_80172378.coins[player] = 0;
            break;
        case 3:
            if (D_80172378.coins[player] > 18) {
                D_80172378.coins[player] = 18;
            }
            D_80172378.credits[player] = D_80172378.coins[player] >> 1;
            break;
        }
        break;
    default:
        switch (D_801859F0 & 0x1F) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            D_80172378.credits[player] += D_80172378.coins[player] * ((D_801859F0 & 0x1F) + 1);
            D_80172378.coins[player] = 0;
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            if (((D_801859F0 & 0x1F) - 7) * 9 < D_80172378.coins[player]) {
                D_80172378.coins[player] = ((D_801859F0 & 0x1F) - 7) * 9;
            }
            D_80172378.credits[player] = D_80172378.coins[player] / ((D_801859F0 & 0x1F) - 7);
            break;
        case 17:
            break;
        }
        break;
    }
}

void func_8001F7A0(void) {
    s32 mode = D_801859F0 & 0x1F;

    switch (mode) {
    case 0:
    case 1:
    {
        u8 n = D_80172378.coins[0] * (mode + 1);

        D_80172378.coins[0] = 0;
        D_80172378.credits[1] = D_80172378.credits[0] += n;
        break;
    }
    case 2:
        if (D_80172378.coins[0] > 18) {
            D_80172378.coins[0] = 18;
        }
        D_80172378.credits[1] = D_80172378.credits[0] = D_80172378.coins[0] >> 1;
        break;
    }
}

void func_8001F838(void) {
    s32 mode = D_801859F0 & 0x1F;

    switch (mode) {
    case 0:
    case 1:
    case 2:
    {
        u8 n = D_80172378.coins[0] * (mode + 1);

        D_80172378.coins[0] = 0;
        D_80172378.credits[1] = D_80172378.credits[0] += n;
        break;
    }
    case 3:
        if (D_80172378.coins[0] > 18) {
            D_80172378.coins[0] = 18;
        }
        D_80172378.credits[1] = D_80172378.credits[0] = D_80172378.coins[0] >> 1;
        break;
    }
}

void func_8001F8D0(s32 arg0) {
    s32 n;
    s32 k;

    switch (D_801C0068.region) {
    case 4:
        n = D_801859F0 & 0x1F;
        switch (n) {
        case 0:
        case 1:
            D_80172378.credits[0] += D_80172378.coins[0] * (n + 1);
            D_80172378.coins[0] = 0;
            D_80172378.credits[1] = D_80172378.credits[0];
            break;
        case 2:
            if (D_80172378.coins[0] > 18) {
                D_80172378.coins[0] = 18;
            }
            D_80172378.credits[0] = D_80172378.coins[0] / 2;
            D_80172378.credits[1] = D_80172378.credits[0];
            break;
        }
        break;
    case 5:
        n = D_801859F0 & 0x1F;
        switch (n) {
        case 0:
        case 1:
        case 2:
            D_80172378.credits[0] += D_80172378.coins[0] * (n + 1);
            D_80172378.coins[0] = 0;
            D_80172378.credits[1] = D_80172378.credits[0];
            break;
        case 3:
            if (D_80172378.coins[0] > 18) {
                D_80172378.coins[0] = 18;
            }
            D_80172378.credits[0] = D_80172378.coins[0] / 2;
            D_80172378.credits[1] = D_80172378.credits[0];
            break;
        }
        break;
    default:
        switch (D_801859F0 & 0x1F) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            D_80172378.credits[0] += D_80172378.coins[0] * ((D_801859F0 & 0x1F) + 1);
            D_80172378.coins[0] = 0;
            D_80172378.credits[1] = D_80172378.credits[0];
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            k = (D_801859F0 & 0x1F) - 7;
            if (k * 9 < D_80172378.coins[0]) {
                D_80172378.coins[0] = k * 9;
            }
            D_80172378.credits[0] = D_80172378.coins[0] / k;
            D_80172378.credits[1] = D_80172378.credits[0];
            break;
        case 17:
            break;
        }
        break;
    }
}

void func_8001FAC4(s32 arg0, s32 arg1) {
    D_80172378.flags |= arg1;
    func_8006DD90(arg0);
}

void func_8001FAF0(s32 arg0, s32 arg1, s32 arg2) {
    s32 mode = D_801859F0 & 0x1F;
    CoinState *p;

    switch (mode) {
    case 0:
    case 1:
        p = (CoinState *)((u8 *)&D_80172378 + arg0);
        if (p->credits[0] + (mode + 1) >= 10) {
            D_80172378.flags |= arg2;
            func_8006DD90(arg1);
        }
        break;
    case 2:
        p = (CoinState *)((u8 *)&D_80172378 + arg0);
        if (p->credits[0] >= 9) {
            D_80172378.flags |= arg2;
            func_8006DD90(arg1);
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
    s32 mode = D_801859F0 & 0x1F;
    CoinState *p;

    switch (mode) {
    case 0:
    case 1:
    case 2:
        p = (CoinState *)((u8 *)&D_80172378 + arg0);
        if (p->credits[0] + (mode + 1) >= 10) {
            D_80172378.flags |= arg2;
            func_8006DD90(arg1);
        }
        break;
    case 3:
        p = (CoinState *)((u8 *)&D_80172378 + arg0);
        if (p->credits[0] >= 9) {
            D_80172378.flags |= arg2;
            func_8006DD90(arg1);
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

    switch (D_801859F0 & 0x1F) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        p = (CoinState *)((u8 *)&D_80172378 + arg0);
        if (p->credits[0] + ((D_801859F0 & 0x1F) + 1) >= 10) {
            D_80172378.flags |= arg2;
            func_8006DD90(arg1);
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
        p = (CoinState *)((u8 *)&D_80172378 + arg0);
        if (p->credits[0] >= 9) {
            D_80172378.flags |= arg2;
            func_8006DD90(arg1);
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
    switch (D_801C0068.region) {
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
    D_80172378.flags |= 3;
    func_8006DD90(2);
    func_8006DD90(0x20);
}

void func_8001FE24(void) {
    s32 mode = D_801859F0 & 0x1F;
    CoinState *p;

    switch (mode) {
    case 0:
    case 1:
        p = &D_80172378;
        if (p->credits[0] + (mode + 1) >= 10) {
            D_80172378.flags |= 3;
            func_8006DD90(2);
            func_8006DD90(0x20);
        }
        break;
    case 2:
        p = &D_80172378;
        if (p->credits[0] >= 9) {
            D_80172378.flags |= 3;
            func_8006DD90(2);
            func_8006DD90(0x20);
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
    s32 mode = D_801859F0 & 0x1F;
    CoinState *p;

    switch (mode) {
    case 0:
    case 1:
    case 2:
        p = &D_80172378;
        if (p->credits[0] + (mode + 1) >= 10) {
            D_80172378.flags |= 3;
            func_8006DD90(2);
            func_8006DD90(0x20);
        }
        break;
    case 3:
        p = &D_80172378;
        if (p->credits[0] >= 9) {
            D_80172378.flags |= 3;
            func_8006DD90(2);
            func_8006DD90(0x20);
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

    switch (D_801859F0 & 0x1F) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        p = &D_80172378;
        if (p->credits[0] + ((D_801859F0 & 0x1F) + 1) >= 10) {
            D_80172378.flags |= 3;
            func_8006DD90(2);
            func_8006DD90(0x20);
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
        p = &D_80172378;
        if (p->credits[0] >= 9) {
            D_80172378.flags |= 3;
            func_8006DD90(2);
            func_8006DD90(0x20);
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
    switch (D_801C0068.region) {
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

    buttons = func_8006DCC8();
    other = mask != 1;
    if ((D_801859F0 & 0x1F) != 17) {
        switch (D_80172378.state.p[id]) {
        case 0:
            if ((buttons & mask) == mask) {
                D_80172378.state.p[id] = 1;
                D_80172378.timer.p[other] = 50;
            }
            break;
        case 1:
            if (!(buttons & mask)) {
                D_80172378.state.p[id] = 0;
                func_8003F028(0, 7, -1);
                D_80172378.unk_10++;
                D_80172378.unk_0A++;
                if (D_80172378.coins[id] < 0xFF) {
                    D_80172378.coins[id]++;
                }
            } else if (--D_80172378.timer.p[other] == 0) {
                D_80172378.state.p[other]++;
            }
            break;
        case 2:
            if (!(buttons & mask)) {
                D_80172378.state.p[other] = 0;
            }
            break;
        }
    } else {
        switch (D_80172378.state.p[id]) {
        case 0:
            if ((buttons & mask) == mask) {
                D_80172378.state.p[id] = 1;
            }
            break;
        case 1:
            if (!(buttons & mask)) {
                D_80172378.state.p[id] = 0;
                func_8003F028(0, 7, -1);
            }
            break;
        }
    }
}

void func_800202C4(s32 mask, s32 id) {
    s32 buttons;
    s32 other;

    buttons = func_8006DCC8();
    other = mask != 1;
    if ((D_801859F0 & 0x1F) != 17) {
        switch (D_80172378.state.p[other]) {
        case 0:
            if ((buttons & mask) == mask) {
                D_80172378.state.p[other] = 1;
                D_80172378.timer.p[other] = 50;
            }
            break;
        case 1:
            if (!(buttons & mask)) {
                D_80172378.state.p[other] = 0;
                func_8003F028(0, 7, -1);
                D_80172378.unk_10++;
                D_80172378.unk_0A++;
                if (D_80172378.coins[0] < 0xFF) {
                    D_80172378.coins[0]++;
                }
            } else if (--D_80172378.timer.p[other] == 0) {
                D_80172378.state.p[other]++;
            }
            break;
        case 2:
            if (!(buttons & mask)) {
                D_80172378.state.p[other] = 0;
            }
            break;
        }
    } else {
        switch (D_80172378.state.p[other]) {
        case 0:
            if ((buttons & mask) == mask) {
                D_80172378.state.p[other] = 1;
            }
            break;
        case 1:
            if (!(buttons & mask)) {
                D_80172378.state.p[other] = 0;
                func_8003F028(0, 7, -1);
            }
            break;
        }
    }
}

void func_80020454(s32 both) {
    switch (D_801859F0 & 0x1F) {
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
            if (D_80172378.credits[0] < 9) {
                D_80172378.credits[0]++;
            }
            if (D_80172378.credits[1] < 9) {
                D_80172378.credits[1]++;
            }
        } else {
            if (D_80172378.credits[0] < 9) {
                D_80172378.credits[0]++;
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
            if (D_80172378.credits[0] < 9) {
                D_80172378.coins[0] += ((s16)D_801859F0 & 0x1F) - 7;
            }
            if (D_80172378.credits[1] < 9) {
                D_80172378.coins[1] += ((s16)D_801859F0 & 0x1F) - 7;
            }
        } else {
            if (D_80172378.credits[0] < 9) {
                D_80172378.coins[0] += ((s16)D_801859F0 & 0x1F) - 7;
            }
        }
        break;
    case 17:
        break;
    }
}

void func_8002058C(s32 arg0) {
    switch (D_801859F0 & 0x1F) {
    case 0:
    case 1:
        if (arg0 != 0) {
            if (D_80172378.credits[0] < 9) {
                D_80172378.credits[0]++;
            }
            if (D_80172378.credits[1] < 9) {
                D_80172378.credits[1]++;
            }
        } else if (D_80172378.credits[0] < 9) {
            D_80172378.credits[0]++;
        }
        break;
    case 2:
        if (arg0 != 0) {
            if (D_80172378.credits[0] < 9) {
                D_80172378.coins[0] += 2;
            }
            if (D_80172378.credits[1] < 9) {
                D_80172378.coins[1] += 2;
            }
        } else if (D_80172378.credits[0] < 9) {
            D_80172378.coins[0] += 2;
        }
        break;
    }
}

void func_800206A4(s32 arg0) {
    switch (D_801859F0 & 0x1F) {
    case 0:
    case 1:
    case 2:
        if (arg0 != 0) {
            if (D_80172378.credits[0] < 9) {
                D_80172378.credits[0]++;
            }
            if (D_80172378.credits[1] < 9) {
                D_80172378.credits[1]++;
            }
        } else if (D_80172378.credits[0] < 9) {
            D_80172378.credits[0]++;
        }
        break;
    case 3:
        if (arg0 != 0) {
            if (D_80172378.credits[0] < 9) {
                D_80172378.coins[0] += 2;
            }
            if (D_80172378.credits[1] < 9) {
                D_80172378.coins[1] += 2;
            }
        } else if (D_80172378.credits[0] < 9) {
            D_80172378.coins[0] += 2;
        }
        break;
    }
}

void func_800207BC(s32 arg0) {
    s32 buttons = func_8006DCC8();
    CoinState *cs = &D_80172378;

    switch (cs->unk_01) {
    case 0:
        if (buttons & 0x20) {
            cs->unk_01 = 1;
        }
        break;
    case 1:
        if (!(buttons & 0x20)) {
            cs->unk_01 = 0;
            func_8003F028(0, 7, -1);
            if ((D_801859F0 & 0x1F) != 17) {
                cs->unk_14++;
                switch (D_801C0068.region) {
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
    switch (D_801859F0 & 0x1F) {
    case 0:
    case 1: {

        D_80172378.credits[arg0]--;
        break;
    }
    case 2: {
        u8 val = D_80172378.coins[arg0];

        D_80172378.credits[arg0]--;
        if (val >= 2) {
            D_80172378.coins[arg0] = val - 2;
        }
        break;
    }
    }
}

void func_80020940(s32 arg0) {
    switch (D_801859F0 & 0x1F) {
    case 0:
    case 1:
    case 2: {

        D_80172378.credits[arg0]--;
        break;
    }
    case 3: {
        u8 val = D_80172378.coins[arg0];

        D_80172378.credits[arg0]--;
        if (val >= 2) {
            D_80172378.coins[arg0] = val - 2;
        }
        break;
    }
    }
}

void func_800209C0(s32 player, s32 id) {
    switch (D_801C0068.region) {
    case 4:
        switch (D_801859F0 & 0x1F) {
        case 0:
        case 1:
            D_80172378.credits[id]--;
            break;
        case 2:
            D_80172378.credits[id]--;
            if (D_80172378.coins[id] >= 2) {
                D_80172378.coins[id] -= 2;
            }
            break;
        }
        break;
    case 5:
        switch (D_801859F0 & 0x1F) {
        case 0:
        case 1:
        case 2:
            D_80172378.credits[id]--;
            break;
        case 3:
            D_80172378.credits[id]--;
            if (D_80172378.coins[id] >= 2) {
                D_80172378.coins[id] -= 2;
            }
            break;
        }
        break;
    default:
        switch (D_801859F0 & 0x1F) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            D_80172378.credits[id]--;
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            D_80172378.credits[id]--;
            if (D_80172378.coins[id] >= (D_801859F0 & 0x1F) - 7) {
                D_80172378.coins[id] -= ((s16)D_801859F0 & 0x1F) - 7;
            }
            break;
        case 17:
            break;
        }
        break;
    }
}

void func_80020B34(void) {
    u32 i;
    s32 *buf;

    D_801C0068.unk_12 = 1;
    buf = (s32 *)0x1F800200;
    buf[1] = D_80172388;
    buf[0] = D_80172388;
    for (i = 0; i < 10; i++) {
        if (func_8006DA14(buf, 8, 0x10) == 8) {
            break;
        }
    }
    buf[1] = D_8017238C;
    buf[0] = D_8017238C;
    for (i = 0; i < 10; i++) {
        if (func_8006DA14(buf, 8, 0x18) == 8) {
            break;
        }
    }
    buf[1] = D_80172390;
    buf[0] = D_80172390;
    for (i = 0; i < 10; i++) {
        if (func_8006DA14(buf, 8, 0x20) == 8) {
            break;
        }
    }
    D_801C0068.unk_12 = 0;
}

void func_80020C38(void) {
    u32 i;
    s32 *buf;
    s32 v;

    D_801C0068.unk_12 = 1;
    v = D_80179474 + D_8017976C + D_801C42A8;
    buf = (s32 *)0x1F800000;
    buf[1] = v;
    buf[0] = v;
    for (i = 0; i < 10; i++) {
        if (func_8006DA14(buf, 8, 0x30) == 8) {
            break;
        }
    }
    D_801C0068.unk_12 = 0;
}

void func_80020CD8(void) {
    CoinState *cs = &D_80172378;

    switch (cs->unk_08) {
    case 0:
        if ((u16)cs->unk_0A != 0) {
            cs->unk_08 = 1;
            cs->unk_09 = 0x20;
            func_8006DCFC(1);
        }
        break;
    case 1:
        if (--cs->unk_09 == 0) {
            cs->unk_09 = 0x20;
            cs->unk_08++;
            func_8006DD2C(1);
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
