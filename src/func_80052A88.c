#include "game.h"

typedef struct {
    u8 state;
    u8 pad_01[3];
    u16 unk_04;
    u16 unk_06;
    u8 pad_08[6];
    u8 name[8];
    s16 cursor;
} NameEntry;

typedef struct {
    s16 x;
    s16 y;
    u8 pad[0x18];
} Unk8007A188;

extern char D_80070674[];
extern Unk8007A188 D_8007A188[4];

void func_80046524(u16 x, u16 y, char *str, s32 color);
s32 sprintf(char *buf, const char *fmt, ...);

void func_80052A88(NameEntry *entry, u8 player) {
    char buf[8];
    u16 timer;
    s32 x;
    s32 y;
    s32 i;
    s32 mode;
    Unk8007A188 *pos;

    if (entry->state != 1 && entry->state != 4) {
        return;
    }
    if (entry->state == 1) {
        timer = entry->unk_04;
    } else {
        timer = entry->unk_06;
    }

    mode = ((D_801C1208 & 0x100) != 0) ? 2 : 0;
    pos = &D_8007A188[mode + player];
    x = pos->x + 25;
    y = pos->y - 3;

    if (entry->state == 4) {
        func_80046524(x, y, (char *)entry->name, (timer & 2) ? 8 : 15);
        return;
    }

    for (i = 0; i < 4; i++) {
        u8 c = entry->name[i];
        if (c != 0) {
            sprintf(buf, D_80070674, c);
            if (i == entry->cursor) {
                func_80046524(x + i * 12, y, buf, (timer & 4) ? 8 : 15);
            } else {
                func_80046524(x + i * 12, y, buf, 8);
            }
        }
    }
}
