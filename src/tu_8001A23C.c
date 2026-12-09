#include "game.h"

void func_8003EEA8(s16 arg0);
void func_80065B80(s32 arg0, s16 arg1, s16 arg2);
void func_8004AD28(s32 x, s32 y, char *str, s32 arg3);
void func_80048ECC(u8 arg0);
typedef struct {
    u8 pad_00[0x38];
    s16 unk_38;
    u8 pad_3A[0x1A];
    u32 unk_54;
    u8 pad_58[0x42];
    u16 unk_9A;
    u8 pad_9C[0x2E4];
    u32 unk_380;
    s32 unk_384;
} Player;

s32 func_8001A23C(PlayerState *p) {
    s32 level = 9;
    s32 sum;
    s32 r;
    s32 i;

    if (p->unk_54 < 18000) {
        level = p->unk_54 / 1800;
    }
    sum = 0;
    r = func_80055F1C() % 180;
    i = 0;
    while (1) {
        sum += D_80073D38[level][i];
        if (sum >= r) {
            break;
        }
        i++;
        if (i >= 18) {
            i = 17;
            break;
        }
    }
    return i;
}

void func_8001A320(PlayerState *obj) {
    u32 flags = obj->flags;

    flags &= ~0x00800000;
    flags &= ~0x01000000;
    flags &= ~0x08000000;
    flags &= ~0x10000000;
    flags &= ~0x20000000;
    flags &= ~0x40000000;
    obj->flags = flags;
}

s32 func_8001A374(PlayerState *p) {
    u32 flags = p->flags;

    if (flags & 0x00800000) {
        return 0;
    }
    if (flags & 0x01000000) {
        return 0;
    }
    if (flags & 0x08000000) {
        return 0;
    }
    if (flags & 0x10000000) {
        return 0;
    }
    if (flags & 0x20000000) {
        return 0;
    }
    if (flags & 0x40000000) {
        return 0;
    }
    return 1;
}

void func_8001A3E0(PlayerState *p) {
    s32 count = 0;
    s32 x;
    s32 y;

    for (y = 16; y < 21; y++) {
        for (x = 1; x < 11; x++) {
            if (p->field[y][x] != 0) {
                count++;
            }
        }
    }
    if (count < 10) {
        p->unk_A8 = 0;
        func_8003EEA8(p->unk_34 + 6);
        p->flags &= ~0x4000;
    } else if (count != p->unk_A8) {
        p->unk_A8 = count;
        func_8003F028(0, 8, p->unk_34 + 6);
        func_80065B80(p->unk_34 + 6, count * 2, count * 2);
    }
}

s32 func_8001A4C0(PlayerState *p) {
    s32 count = 0;
    s32 x;
    s32 y;
    s32 n;

    for (y = 1; y < 21; y++) {
        for (x = 1, n = 0; x < 11; x++) {
            if (p->field[y][x] == 0) {
                n++;
            }
        }
        if (n == 1) {
            if (y < 10) {
                if (p->field[y][y] == 0) {
                    if (p->field[y + 1][y] != 0) {
                        count++;
                    }
                } else {
                    y = 22;
                }
            } else {
                n = 20 - y;
                if (p->field[y][n] == 0) {
                    if (p->field[y + 1][n] != 0) {
                        count++;
                    }
                } else {
                    y = 22;
                }
            }
        } else {
            y = 22;
        }
    }
    return count;
}

void func_8001A5A8(PlayerState *p) {
    s32 n = func_8001A4C0(p);
    Object *o;

    if (n >= 5) {
        o = func_8004FDF4();
        if (o != NULL) {
            o->active = 1;
            o->type = 7;
            o->arg = n - 1;
            o->unk_0E = p->unk_34 == 0 ? 0x200 : 0x400;
            if (D_801C1208 & 0x100) {
                if (p->unk_34) {
                    o->unk_AA = 0xF7;
                } else {
                    o->unk_AA = 0x2B;
                }
            } else {
                o->unk_AA = 0x93;
            }
            o->unk_AE = 0xAA;
        }
    }
}

void func_8001A664(PlayerState *p) {
    s32 n = func_8001A4C0(p);
    s32 x;

    if (n >= 5) {
        sprintf((char *)0x1F800000, "SECRET GRADE", n);
        x = 0x70;
        if (D_801C1208 & 0x100) {
            x = 0xA;
            if (p->unk_34 != 0) {
                x = 0xD6;
            }
        }
        func_8004AD28(x, 0x96, (char *)0x1F800000, 0xE);
    }
}

void func_8001A6E4(PlayerState *p, u8 col, u8 row, u32 lines) {
    s32 i;
    s32 j;
    s32 y;
    s32 x;
    Object *o;

    for (i = 1; i < 21; i++) {
        for (j = 1; j < 11; j++) {
            p->field[i][j] &= ~0x100;
        }
    }
    p->unk_9A &= ~0x100;
    func_80048ECC(p->unk_34);
    for (y = 1; y < 21; y++) {
        if (lines & (1 << y)) {
            for (x = 1; x < 11; x++) {
                if (y != row || x != col) {
                    p->field[y][x] = (p->field[y][x] & ~0xF) | 1;
                }
            }
        }
    }
    o = func_8004FDF4();
    if (o != NULL) {
        o->active = 1;
        o->type = 1;
        o->arg = p->unk_98;
        o->unk_AA = col;
        o->unk_AE = row;
        o->owner = p;
    }
    p->unk_36 = col;
    p->unk_37 = row;
}

void func_8001A834(Player *p) {
    s32 tries;
    s32 level;
    s32 sum;
    s32 r;
    s32 i;
    s32 piece;

    tries = 0;
    p->unk_38 = 0;
    p->unk_9A = (p->unk_9A | 0x100) & 0x7FF;
    do {
        level = 9;
        if (p->unk_54 < 18000) {
            level = p->unk_54 / 1800;
        }
        sum = 0;
        r = func_80055F1C() % 180;
        i = 0;
        while (1) {
            sum += D_80073D38[level][i];
            if (sum >= r) {
                break;
            }
            i++;
            if (i >= 18) {
                i = 17;
                break;
            }
        }
        piece = i;
        if (p->unk_380 & (1 << piece)) {
            p->unk_380 &= ~(1 << piece);
            break;
        }
        tries++;
    } while (tries < 10000);
    p->unk_9A |= (piece + 1) << 11;
    p->unk_384++;
    if (p->unk_384 == 10) {
        p->unk_384 = 0;
        p->unk_380 = 0xFFFFF;
    }
}
