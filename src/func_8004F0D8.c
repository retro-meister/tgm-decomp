#include "psyq.h"

typedef struct {
    RECT rect;
    u32 unk_08;
    u16 clut[16];
    u32 stp_mask;
    u16 r[16];
    s16 dr[16];
    u16 g[16];
    s16 dg[16];
    u16 b[16];
    s16 db[16];
    s16 count;
    s16 frames;
} ClutFade;

extern ClutFade D_801774D0[32];

s32 func_8004F0D8(void) {
    s16 i;
    s16 j;

    for (i = 0; i < 32; i++) {
        if (D_801774D0[i].frames != 0) {
            for (j = 0; j < D_801774D0[i].count; j++) {
                D_801774D0[i].r[j] += D_801774D0[i].dr[j];
                D_801774D0[i].g[j] += D_801774D0[i].dg[j];
                D_801774D0[i].b[j] += D_801774D0[i].db[j];
                D_801774D0[i].clut[j] = ((D_801774D0[i].r[j] & 0x7C00) >> 10) | ((D_801774D0[i].g[j] & 0x7C00) >> 5) | (D_801774D0[i].b[j] & 0x7C00);
                if (D_801774D0[i].stp_mask & (1 << j)) {
                    D_801774D0[i].clut[j] |= 0x8000;
                }
            }
            LoadImage(&D_801774D0[i].rect, (u32 *)D_801774D0[i].clut);
            D_801774D0[i].frames--;
        }
    }
}
