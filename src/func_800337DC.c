#include "game.h"

typedef struct {
    SPRT logo[2];
    SPRT logo2[2];
    DR_TPAGE tpage[2];
    DR_TPAGE tpage2[2];
} LogoWork;

extern u8 *D_80179768;
extern char D_8006F504[];
extern char D_8006F594[];

void func_800396E4(void);
s32 func_80039728(u8 type, u8 arg, s16 timer);
void func_80039548(void);
void func_8003F8F0(u32 *addr, s32 id);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void func_8005018C(u8 *ot, void *prim);

void func_800337DC(void) {
    LogoWork *w = (LogoWork *)0x801C9000;

    switch (D_801711D4->state[2]) {
    case 0:
        D_801711D4->unk_5C = 360;
        D_801711D4->unk_5E = 0;
        D_801711D4->state[2]++;
        func_80059000(1);
        func_800396E4();
        func_80039728(1, 0, 30);
        D_801C0068.unk_06 = 0;
        func_8003F4F4((void *)0x801C9000, D_8006F504);
        func_8003F8F0((u32 *)0x801C9000, 0);
        func_8003F4F4((void *)0x801C9000, D_8006F594);
        func_8003F8F0((u32 *)0x801C9000, 0);
        func_80058934(&w->logo[0]);
        func_8005881C(&w->logo[0], 0);
        w->logo[0].clut = 0x7C14;
        w->logo[0].r0 = 0x80;
        w->logo[0].g0 = 0x80;
        w->logo[0].b0 = 0x80;
        w->logo[0].x0 = 0;
        w->logo[0].y0 = 0;
        w->logo[0].u0 = 0;
        w->logo[0].v0 = 0;
        w->logo[0].w = 0x100;
        w->logo[0].h = 0xF0;
        w->logo[1] = w->logo[0];
        func_80058934(&w->logo2[0]);
        func_8005881C(&w->logo2[0], 0);
        w->logo2[0].clut = 0x7C14;
        w->logo2[0].r0 = 0x80;
        w->logo2[0].g0 = 0x80;
        w->logo2[0].b0 = 0x80;
        w->logo2[0].x0 = 0x100;
        w->logo2[0].y0 = 0;
        w->logo2[0].u0 = 0;
        w->logo2[0].v0 = 0;
        w->logo2[0].w = 0x40;
        w->logo2[0].h = 0xF0;
        w->logo2[1] = w->logo2[0];
        func_80058A40(&w->tpage[0], 1, 0, 0xB5);
        w->tpage[1] = w->tpage[0];
        func_80058A40(&w->tpage2[0], 1, 0, 0xB7);
        w->tpage2[1] = w->tpage2[0];
    case 1:
        if (--D_801711D4->unk_5C == 0) {
            func_800396E4();
            func_80039728(0, 0, 30);
            D_801711D4->unk_5C = 30;
            D_801711D4->state[2]++;
            D_801C0068.unk_06 = 1;
        }
        func_80039548();
        func_8005018C(D_80179768 + 0x80, &w->logo[D_80179770]);
        func_8005018C(D_80179768 + 0x84, &w->logo2[D_80179770]);
        func_8005018C(D_80179768 + 0x80, &w->tpage[D_80179770]);
        func_8005018C(D_80179768 + 0x84, &w->tpage2[D_80179770]);
        break;
    case 2:
        if (--D_801711D4->unk_5C == 0) {
            D_801711D4->state[2]++;
            func_80059000(0);
            break;
        }
        func_80039548();
        func_8005018C(D_80179768 + 0x80, &w->logo[D_80179770]);
        func_8005018C(D_80179768 + 0x84, &w->logo2[D_80179770]);
        func_8005018C(D_80179768 + 0x80, &w->tpage[D_80179770]);
        func_8005018C(D_80179768 + 0x84, &w->tpage2[D_80179770]);
        break;
    case 3:
        D_801711D4->unk_5C = 360;
        D_801711D4->state[2]++;
        func_800396E4();
        func_80039728(1, 0, 30);
        func_80059000(1);
        func_80058A40(&w->tpage[0], 1, 0, 0xBD);
        w->tpage[1] = w->tpage[0];
        func_80058A40(&w->tpage2[0], 1, 0, 0xBF);
        w->tpage2[1] = w->tpage2[0];
        w->logo[0].clut = 0x7C34;
        w->logo[1].clut = 0x7C34;
        w->logo2[0].clut = 0x7C34;
        w->logo2[1].clut = 0x7C34;
        break;
    case 4:
        if (--D_801711D4->unk_5C == 0) {
            func_800396E4();
            func_80039728(0, 0, 30);
            D_801711D4->unk_5C = 30;
            D_801711D4->state[2]++;
        }
        func_8005018C(D_80179768 + 0x80, &w->logo[D_80179770]);
        func_8005018C(D_80179768 + 0x84, &w->logo2[D_80179770]);
        func_8005018C(D_80179768 + 0x80, &w->tpage[D_80179770]);
        func_8005018C(D_80179768 + 0x84, &w->tpage2[D_80179770]);
        break;
    case 5:
        if (--D_801711D4->unk_5C == 0) {
            D_801711D4->state[2]++;
        }
        func_8005018C(D_80179768 + 0x80, &w->logo[D_80179770]);
        func_8005018C(D_80179768 + 0x84, &w->logo2[D_80179770]);
        func_8005018C(D_80179768 + 0x80, &w->tpage[D_80179770]);
        func_8005018C(D_80179768 + 0x84, &w->tpage2[D_80179770]);
        break;
    case 6:
        D_801711D4->state[2] = 0;
        D_801711D4->unk_5E = 0;
        D_801711D4->unk_5C = 0;
        D_801711D4->state[1]++;
        func_80059000(0);
        break;
    }
}
