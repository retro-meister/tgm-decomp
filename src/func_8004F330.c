#include "psyq.h"

typedef struct {
    RECT rect;
    u32 unk_08;
    u16 clut[16];
    u32 stp_mask;
    s16 r[16];
    s16 dr[16];
    s16 g[16];
    s16 dg[16];
    s16 b[16];
    s16 db[16];
    s16 count;
    s16 frames;
} ClutFade;

extern ClutFade D_801774D0[32];

s16 func_8004F330(u16 clut, s16 x_off, u16 *src, u16 *dst, s16 count, s16 frames) {
    s16 i;
    s16 j;
    ClutFade *p;

    if (count > 16) {
        count = 16;
    }
    for (i = 0; i < 32; i++) {
        if (D_801774D0[i].frames == 0) {
            p = &D_801774D0[i];
            p->rect.h = 1;
            p->rect.x = ((clut % 64) * 16) + x_off;
            p->rect.y = clut / 64;
            p->rect.w = count;
            p->stp_mask = 0;
            for (j = 0; j < count; j++) {
                if (src[j] == 0 || dst[j] == 0) {
                    p->r[j] = p->dr[j] = 0;
                    p->g[j] = p->dg[j] = 0;
                    p->b[j] = p->db[j] = 0;
                } else {
                    p->r[j] = (src[j] << 10) & 0x7C00;
                    p->g[j] = (src[j] << 5) & 0x7C00;
                    p->b[j] = src[j] & 0x7C00;
                    p->dr[j] = (((dst[j] << 10) & 0x7C00) - p->r[j]) / frames;
                    p->dg[j] = (((dst[j] << 5) & 0x7C00) - p->g[j]) / frames;
                    p->db[j] = ((dst[j] & 0x7C00) - p->b[j]) / frames;
                }
                if (dst[j] & 0x8000) {
                    p->stp_mask |= 1 << j;
                }
            }
            p->count = count;
            p->frames = frames;
            return i;
        }
    }
    return -1;
}
