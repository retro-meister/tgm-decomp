#include "game.h"

typedef struct {
    s16 mode;
    u8 pad_02[10];
    s16 dir[3];
} BgColorAnim;

void func_80048D40(s16 idx, POLY_G4 *p);

void func_80048BA8(BgColorAnim *anim, POLY_G4 *poly, s16 idx) {
    s32 dir;
    s32 next;
    s32 step;

    dir = anim->dir[anim->mode];
    switch (anim->mode) {
    case 0:
        step = dir * 3;
        next = poly->g0 + step;
        if (dir == -1 && next < 0xB4) {
            dir = 1;
        }
        if (dir == 1 && next > 0xFF) {
            dir = -1;
        }
        step = dir * 3;
        poly->g0 += step;
        poly->g1 += step;
        poly->g2 += step;
        poly->g3 += step;
        break;
    case 1:
        next = poly->r0;
        step = dir * 10;
        next += step;
        if (dir == -1 && next < 0xA0) {
            dir = 1;
        }
        if (dir == 1 && next > 0xC8) {
            dir = -1;
        }
        step = dir * 10;
        poly->r0 += step;
        poly->r1 += step;
        poly->r2 += step;
        poly->r3 += step;
        poly->g2 += step;
        poly->g3 += step;
        break;
    case 2:
        func_80048D40(idx, poly);
        break;
    }
    anim->dir[anim->mode] = dir;
}
