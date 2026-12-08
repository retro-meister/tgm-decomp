#include "game.h"

typedef struct {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    u8 dr_env[0x40];
} DRAWENV;

typedef struct {
    POLY_F4 poly[2];
} Bar;

#define BARS ((Bar *)0x801E6000)

extern char D_8006E718[];
extern char D_8006E738[];
extern char D_8006E73C[];
extern char D_8006E740[];
extern char D_8006E758[];
extern char D_8006E75C[];
extern char D_8006E764[];
extern char D_8006E76C[];
extern u32 *D_80179768;

void func_8005018C(u32 *ot, void *prim);

void func_8002BE24(void) {
    u32 *ot;
    s32 i;
    POLY_F4 *q;
    Bar *p;

    p = BARS;
    ot = &D_80179768[0x421];
    switch (D_801711D4->state[2]) {
    case 0:
        D_801711D4->state[2] = 1;
        ((DRAWENV *)0x801E8014)->r0 = 0;
        ((DRAWENV *)0x801E8014)->g0 = 0;
        ((DRAWENV *)0x801E8014)->b0 = 0;
        ((DRAWENV *)0x801E90EC)->r0 = 0;
        ((DRAWENV *)0x801E90EC)->g0 = 0;
        ((DRAWENV *)0x801E90EC)->b0 = 0;
        for (i = 0; i < 32; i++) {
            q = &p[i].poly[0];
            func_800588BC(q);
            q->x0 = 0x60 + i * 10;
            q->y0 = 0x3B;
            q->x1 = 0x6A + i * 10;
            q->y1 = 0x3B;
            q->x2 = 0x60 + i * 10;
            q->y2 = 0x53;
            q->x3 = 0x6A + i * 10;
            q->y3 = 0x53;
            if (i == 31) {
                p[i].poly[0].r0 = 0xFF;
                p[i].poly[0].g0 = 0;
                p[i].poly[0].b0 = 0;
            } else {
                q->r0 = i * 8;
                q->g0 = 0;
                q->b0 = 0;
            }
            p[i].poly[1] = p[i].poly[0];
        }
        for (i = 0; i < 32; i++) {
            q = &(p + i)[32].poly[0];
            func_800588BC(q);
            q->x0 = 0x60 + i * 10;
            q->y0 = 0x57;
            q->x1 = 0x6A + i * 10;
            q->y1 = 0x57;
            q->x2 = 0x60 + i * 10;
            q->y2 = 0x6F;
            q->x3 = 0x6A + i * 10;
            q->y3 = 0x6F;
            if (i == 31) {
                p[i + 32].poly[0].r0 = 0;
                p[i + 32].poly[0].g0 = 0xFF;
                p[i + 32].poly[0].b0 = 0;
            } else {
                q->r0 = 0;
                q->g0 = i * 8;
                q->b0 = 0;
            }
            p[i + 32].poly[1] = p[i + 32].poly[0];
        }
        for (i = 0; i < 32; i++) {
            q = &(p + i)[64].poly[0];
            func_800588BC(q);
            q->x0 = 0x60 + i * 10;
            q->y0 = 0x73;
            q->x1 = 0x6A + i * 10;
            q->y1 = 0x73;
            q->x2 = 0x60 + i * 10;
            q->y2 = 0x8B;
            q->x3 = 0x6A + i * 10;
            q->y3 = 0x8B;
            if (i == 31) {
                p[i + 64].poly[0].r0 = 0;
                p[i + 64].poly[0].g0 = 0;
                p[i + 64].poly[0].b0 = 0xFF;
            } else {
                q->r0 = 0;
                q->g0 = 0;
                q->b0 = i * 8;
            }
            p[i + 64].poly[1] = p[i + 64].poly[0];
        }
        for (i = 0; i < 32; i++) {
            q = &(p + i)[96].poly[0];
            func_800588BC(q);
            q->x0 = 0x60 + i * 10;
            q->y0 = 0x8F;
            q->x1 = 0x6A + i * 10;
            q->y1 = 0x8F;
            q->x2 = 0x60 + i * 10;
            q->y2 = 0xA7;
            q->x3 = 0x6A + i * 10;
            q->y3 = 0xA7;
            if (i == 31) {
                p[i + 96].poly[0].r0 = 0xFF;
                p[i + 96].poly[0].g0 = 0xFF;
                p[i + 96].poly[0].b0 = 0xFF;
            } else {
                q->r0 = i * 8;
                q->g0 = i * 8;
                q->b0 = i * 8;
            }
            p[i + 96].poly[1] = p[i + 96].poly[0];
        }
    case 1:
        for (i = 0; i < 128; i++, p++) {
            func_8005018C(ot, &p->poly[D_80179770]);
        }
        for (i = 0; i < 16; i++) {
            sprintf((char *)0x1F800000, D_8006E738, i);
            func_8004AD28(0x6A + i * 20, 0x32, (char *)0x1F800000, 0);
        }
        for (i = 0; i < 15; i++) {
            sprintf((char *)0x1F800000, D_8006E73C, i);
            func_8004AD28(0x74 + i * 20, 0x32, (char *)0x1F800000, 0);
        }
        break;
    }
    func_8004AD28(0xB8, 0x18, D_8006E740, 0);
    func_8004AD28(0xA0, 0xD8, D_8006E718, 0);
    func_8004AD28(0x30, 0x43, D_8006E758, 2);
    func_8004AD28(0x30, 0x5F, D_8006E75C, 6);
    func_8004AD28(0x30, 0x7B, D_8006E764, 4);
    func_8004AD28(0x30, 0x97, D_8006E76C, 0);
    if ((D_801C2128[0] & 0x880) == 0x880) {
        D_801711D4->state[0]--;
        for (i = 1; i < 7; i++) {
            D_801711D4->state[i] = 0;
        }
    }
}
