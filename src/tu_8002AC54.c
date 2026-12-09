#include "game.h"

void func_8004F724(s32 arg0);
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
extern s16 D_8012B548;
typedef struct {
    s16 x;
    s16 y;
    char *text;
} MenuItem;
typedef struct {
    MenuItem item[9];
} Menu;
void func_80042710(void);
void func_8004F6C4(s32, void (*)(void));

void func_8002ACF4(void);
void func_8002AEF8(void);
s32 func_8002AF98(Process *arg0);

void func_8002CD10();
void func_8002D2C0();
void func_8002C374();
void func_8002BE24();
void func_8002BA1C();
void func_8002C6F8();
void func_8002D534();
void func_8002E3D0();

void (*D_8007254C[])(Process *) = {
    func_8002CD10, func_8002D2C0, func_8002C374, func_8002BE24, func_8002BA1C, func_8002C6F8,
    func_8002D534, func_8002E3D0,
};

void func_8002AC54(void) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        D_801711D4->state[i] = 0;
    }
    while (1) {
        switch (D_801711D4->state[7]) {
        case 0:
            func_8002ACF4();
            break;
        case 1:
            func_8002AEF8();
            break;
        }
        func_8004F724(1);
    }
}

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

void func_8002AEF8(void) {
    Process *p = D_801711D4;

    switch (p->state[0]) {
    case 0:
        p->state[0] = 1;
        D_8012B548 = 0;
        break;
    case 1:
        p->state[0] = 2;
        break;
    case 2:
        func_8002AF98(p);
        break;
    default:
        D_8007254C[D_8012B548](p);
        break;
    }
}

s32 func_8002AF98(Process *arg0) {
    Menu menu = {
        {
            { 0xB8, 0x30, "1.  INPUT" },
            { 0xB8, 0x40, "2.  OUTPUT" },
            { 0xB8, 0x50, "3.  SOUND" },
            { 0xB8, 0x60, "4.  COLOR" },
            { 0xB8, 0x70, "5.  DOT CROSS HATCH" },
            { 0xB8, 0x80, "6.  GAME DATA" },
            { 0xB8, 0x90, "7.  CONFIGURATION" },
            { 0xB8, 0xA0, "8.  MEMORY CHECK" },
            { 0xB8, 0xB0, "9.  EXIT" },
        },
    };
    RECT rect;
    s32 i;
    s32 mode;

    if (D_801C0068.region == 1 || D_801C0068.region == 3) {
        mode = 0xE9;
    } else {
        mode = 0xE0;
    }
    ((DRAWENV *)0x801E8014)->r0 = 0;
    ((DRAWENV *)0x801E8014)->g0 = 0;
    ((DRAWENV *)0x801E8014)->b0 = 0;
    ((DRAWENV *)0x801E90EC)->r0 = 0;
    ((DRAWENV *)0x801E90EC)->g0 = 0;
    ((DRAWENV *)0x801E90EC)->b0 = 0;
    if (D_801C2120[0] & 0x1000) {
        if (--D_8012B548 < 0) {
            D_8012B548 = 8;
        }
    }
    if (D_801C2120[0] & 0x4000) {
        if (++D_8012B548 >= 9) {
            D_8012B548 = 0;
        }
    }
    func_8004AD28(0xB8, 0x18, "T E S T  M E N U", 0);
    func_8004AD28(0xA8, 0xD8, "SELECT = 1P UP or DOWN", 0);
    func_8004AD28(0xA8, 0xE0, "START  = 1P SHOT1", 0);
    func_8004AD28(0xA0, D_8012B548 * 0x10 + 0x30, ">", 1);
    for (i = 0; i < 9; i++) {
        if (i == D_8012B548) {
            func_8004AD28(menu.item[i].x, menu.item[i].y, menu.item[i].text, 1);
        } else if (i == 6) {
            if (mode != (s16)D_801859F0 || D_801C1204 != 0) {
                func_8004AD28(menu.item[i].x, menu.item[i].y, menu.item[i].text, 2);
            } else {
                func_8004AD28(menu.item[i].x, menu.item[i].y, menu.item[i].text, 0);
            }
        } else {
            func_8004AD28(menu.item[i].x, menu.item[i].y, menu.item[i].text, 0);
        }
    }
    if (D_801C2120[0] & 0x80) {
        if (D_8012B548 == 8) {
            rect.w = 0x3FF;
            rect.x = 0;
            rect.y = 0;
            rect.h = 0x1FF;
            ClearImage(&rect, 0, 0, 0);
            func_80059000(0);
            func_8004F6C4(0, func_80042710);
            for (i = 7; i >= 0; i--) {
                D_801711D4->state[i] = 0;
            }
            func_80059098(0);
            func_8005DC4C(0x140, 0xF0, 0, 0, 0);
            func_80060D2C(0xA0, 0x80);
            func_8005762C(&((DB *)0x801E8000)[0].draw, 0, 0, 0x140, 0xF0);
            func_800576E0(&((DB *)0x801E8000)[0].disp, 0, 0xF0, 0x140, 0xF0);
            func_8005762C(&((DB *)0x801E8000)[1].draw, 0, 0xF0, 0x140, 0xF0);
            func_800576E0(&((DB *)0x801E8000)[1].disp, 0, 0, 0x140, 0xF0);
            ((DB *)0x801E8000)[0].draw.isbg = ((DB *)0x801E8000)[1].draw.isbg = 1;
            ((DB *)0x801E8000)[0].draw.dtd = ((DB *)0x801E8000)[1].draw.dtd = 1;
            func_80059000(1);
        } else {
            D_801711D4->state[0]++;
        }
    }
}
