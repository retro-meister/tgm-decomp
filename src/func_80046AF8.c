#include "game.h"

typedef struct {
    s16 x, y;
} Pos16;

typedef struct {
    SPRT sprt[6];
    DR_TPAGE tpage;
} SprtGroup6;

typedef struct {
    u8 pad_00[0xE];
    u8 unk_0E;
    u8 pad_0F[0x5];
} NvEntry;

void func_80028518(u16 x, u16 y, char *str, s32 color);
void func_8005018C(void *ot, void *prim);

extern char D_800702A4[];
extern Pos16 D_800747A4[6];
extern u8 *D_8013C7D8;
extern SprtGroup6 D_8013D8C8[2];
extern NvEntry D_80170330[3];
extern NvEntry D_80171198[3];
extern u8 *D_80179768;

void func_80046AF8(void) {
    char buf[8];
    SprtGroup6 *g;
    SPRT *s;
    s32 i;
    s32 count;
    u8 val;
    s32 x;
    s32 y;

    count = 0;
    g = &D_8013D8C8[D_80179770];
    D_8013C7D8 = D_80179768 + 0x180;
    for (i = 0; i < 6; i++) {
        if (i < 3) {
            val = D_80170330[i].unk_0E;
        } else {
            val = D_80171198[i - 3].unk_0E;
        }
        if (val != 0) {
            s = &g->sprt[i];
            x = D_800747A4[i].x;
            y = D_800747A4[i].y;
            sprintf(buf, D_800702A4, val);
            func_80028518(x + 0x94, y + 4, buf, 0);
            s->x0 = x + 0x87;
            s->y0 = y + 1;
            func_8005018C(D_8013C7D8, s);
            count++;
        }
    }
    if (count != 0) {
        func_8005018C(D_8013C7D8, &g->tpage);
    }
}
