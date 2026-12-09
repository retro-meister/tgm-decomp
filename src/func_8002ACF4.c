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
    u8 disp[0x14];
    DRAWENV draw;
    u32 ot[0x41A];
} DB;

extern u16 D_801C5C16;

void func_80059098(s32);
void func_8005DC4C(s32, s32, s32, s32, s32);
void func_80060D2C(s32, s32);
void func_8005762C(DRAWENV *, s32, s32, s32, s32);
void func_800576E0(void *, s32, s32, s32, s32);
void func_800396E4(void);
void func_8003EDF4(s32);
void func_8003EECC(void);
void func_8004F7AC(s32);
void func_8006DD90(s32);

void func_8002ACF4(void) {
    RECT rect;
    s32 sw;
    PlayerState *p1;
    PlayerState *p2;

    sw = func_8006DCC8();
    if ((D_801C5C16 & 1) || (sw & 0x10)) {
        D_801711D4->state[7]++;
        rect.w = 0x300;
        rect.x = 0;
        rect.y = 0;
        rect.h = 0x1E0;
        p1 = &D_80176938[0];
        p2 = &D_80176938[1];
        p1->flags &= ~0x80000;
        p2->flags &= ~0x80000;
        ClearImage(&rect, 0, 0, 0);
        func_80059000(0);
        func_80059098(0);
        func_8005DC4C(0x200, 0xF0, 0, 0, 0);
        func_80060D2C(0x100, 0x80);
        func_8005762C(&((DB *)0x801E8000)[0].draw, 0, 0, 0x200, 0xF0);
        func_800576E0(&((DB *)0x801E8000)[0].disp, 0, 0xF0, 0x200, 0xF0);
        func_8005762C(&((DB *)0x801E8000)[1].draw, 0, 0xF0, 0x200, 0xF0);
        func_800576E0(&((DB *)0x801E8000)[1].disp, 0, 0, 0x200, 0xF0);
        ((DB *)0x801E8000)[0].draw.isbg = ((DB *)0x801E8000)[1].draw.isbg = 1;
        ((DB *)0x801E8000)[0].draw.dtd = ((DB *)0x801E8000)[1].draw.dtd = 1;
        func_80059000(1);
        func_800396E4();
        func_8003EDF4(0);
        func_8003EECC();
        D_801C0068.unk_01 = 1;
        D_801C0068.unk_03 = 0;
        D_801C0068.unk_02 = 1;
        func_8004F7AC(0);
        func_8004F7AC(1);
        func_80020B34();
        D_80172378.timer.both = 0;
        D_80172378.credits[1] = 0;
        D_80172378.credits[0] = 0;
        D_80172378.coins[1] = 0;
        D_80172378.coins[0] = 0;
        D_80172378.state.both = 0;
        D_80172378.unk_01 = 0;
        D_80172378.flags = 3;
        func_8006DD90(2);
        func_8006DD90(0x20);
    }
}
