#include "game.h"

typedef struct {
    u8 state;
    u8 pad_01[3];
    s16 timer;
    s16 count;
    u8 pad_08[6];
    s16 x;
} Unk801606D0;

extern Unk801606D0 *D_801606D0[2];
extern char *D_8007A6D8[6];
extern u8 D_8007A6F0[6];

void func_80053FB8(PlayerState *p);
void func_8004AE68(s32 x, s32 y, char *str, s32 color);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);
s32 strlen(char *s);

s32 func_80053C6C(PlayerState *p) {
    Unk801606D0 *s;
    s32 i;
    s32 y;
    s32 idx;
    s32 x;
    s32 y2;
    s32 c;
    s32 t;

    idx = p->unk_34;
    D_801606D0[0] = (Unk801606D0 *)0x801DEFD0;
    D_801606D0[1] = (Unk801606D0 *)0x801E7400;
    s = D_801606D0[idx];
    switch (s->state) {
    case 0:
        s->timer = 60;
        s->count = 0;
        s->state++;
        break;
    case 1:
        if (--s->timer == 0) {
            p->flags |= 8;
            func_8003F028(0, 0xC, -1);
            s->timer = 600;
            s->state++;
        }
        break;
    case 2:
        if (!(D_801C1208 & 3)) {
            s->timer--;
        }
        if (s->timer == 0) {
            s->state++;
        }
        if (s->timer % 50 == 0) {
            func_80053FB8(p);
        }
        if (D_801C2120[p->unk_34] & 0xF0F0) {
            if (++s->count % 10 == 0) {
                func_80053FB8(p);
            }
        }
        for (i = 0; i < 6; i++) {
            y = i * 10 + 80;
            if (i == 0) {
                y2 = y;
                t = s->x;
                x = t - 2;
                c = s->timer < 181;
                if (!c && (s->timer & 2)) {
                    do {
                        func_8004AE68(x, y2, D_8007A6D8[0], 15);
                    } while (0);
                } else {
                    func_8004AE68(x, y2, D_8007A6D8[0], 8);
                }
            } else {
                y2 = y;
                x = s->x - (strlen(D_8007A6D8[i]) * 4 - 40);
                func_8004AD28(x, y2, D_8007A6D8[i], D_8007A6F0[i]);
            }
        }
        break;
    case 3:
        p->flags &= ~8;
        p->flags &= ~0x100000;
        p->flags |= 0x200000;
        return 0;
    default:
        return 0;
    }
    if (!(p->flags & 0x100000)) {
        p->flags |= 0x200000;
    }
    return 1;
}
