#include "game.h"

void Sound_KeyOff(s16 voice);
s32 Item_Roll(PlayerState *p) {
    s32 level = 9;
    s32 sum;
    s32 r;
    s32 i;

    if (p->time < 18000) {
        level = p->time / 1800;
    }
    sum = 0;
    r = rand() % 180;
    i = 0;
    while (1) {
        sum += g_item_weights[level][i];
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

void Player_ClearSecretModes(PlayerState *obj) {
    u32 flags = obj->flags;

    flags &= ~0x00800000;
    flags &= ~0x01000000;
    flags &= ~0x08000000;
    flags &= ~0x10000000;
    flags &= ~0x20000000;
    flags &= ~0x40000000;
    obj->flags = flags;
}

s32 Player_NoSecretModes(PlayerState *p) {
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

void Field_UpdateDanger(PlayerState *p) {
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
        p->danger_blocks = 0;
        Sound_KeyOff(p->index + 6);
        p->flags &= ~0x4000;
    } else if (count != p->danger_blocks) {
        p->danger_blocks = count;
        Sound_Play(0, 8, p->index + 6);
        SsUtSetVVol(p->index + 6, count * 2, count * 2);
    }
}

s32 SecretGrade_Count(PlayerState *p) {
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

void SecretGrade_Show(PlayerState *p) {
    s32 n = SecretGrade_Count(p);
    Object *o;

    if (n >= 5) {
        o = Object_Alloc();
        if (o != NULL) {
            o->active = 1;
            o->type = 7;
            o->arg = n - 1;
            o->u.secret_grade.play_flag = p->index == 0 ? 0x200 : 0x400;
            if (g_mode_flags_latched & 0x100) {
                if (p->index) {
                    o->pos_x = 0xF7;
                } else {
                    o->pos_x = 0x2B;
                }
            } else {
                o->pos_x = 0x93;
            }
            o->pos_y = 0xAA;
        }
    }
}

void SecretGrade_Print(PlayerState *p) {
    s32 n = SecretGrade_Count(p);
    s32 x;

    if (n >= 5) {
        sprintf((char *)HW_PTR(0x1F800000), "SECRET GRADE", n);
        x = 0x70;
        if (g_mode_flags_latched & 0x100) {
            x = 0xA;
            if (p->index != 0) {
                x = 0xD6;
            }
        }
        Text_Print(x, 0x96, (char *)HW_PTR(0x1F800000), 0xE);
    }
}

void Item_Activate(PlayerState *p, u8 col, u8 row, u32 lines) {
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
    p->next_piece &= ~0x100;
    VsHud_ClearNextItem(p->index);
    for (y = 1; y < 21; y++) {
        if (lines & (1 << y)) {
            for (x = 1; x < 11; x++) {
                if (y != row || x != col) {
                    p->field[y][x] = (p->field[y][x] & ~0xF) | 1;
                }
            }
        }
    }
    o = Object_Alloc();
    if (o != NULL) {
        o->active = 1;
        o->type = 1;
        o->arg = p->item;
        o->pos_x = col;
        o->pos_y = row;
        o->owner = p;
    }
    p->item_col = col;
    p->item_row = row;
}

void Item_Attach(PlayerState *p) {
    s32 tries;
    s32 level;
    s32 sum;
    s32 r;
    s32 i;
    s32 piece;

    tries = 0;
    p->item_counter = 0;
    p->next_piece = (p->next_piece | 0x100) & 0x7FF;
    do {
        level = 9;
        if (p->time < 18000) {
            level = p->time / 1800;
        }
        sum = 0;
        r = rand() % 180;
        i = 0;
        while (1) {
            sum += g_item_weights[level][i];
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
        if (p->item_bag & (1 << piece)) {
            p->item_bag &= ~(1 << piece);
            break;
        }
        tries++;
    } while (tries < 10000);
    p->next_piece |= (piece + 1) << 11;
    p->item_bag_count++;
    if (p->item_bag_count == 10) {
        p->item_bag_count = 0;
        p->item_bag = 0xFFFFF;
    }
}
