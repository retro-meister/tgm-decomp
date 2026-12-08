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

typedef struct {
    s16 x;
    s16 y;
    char *text;
} MenuItem;

typedef struct {
    MenuItem item[9];
} Menu;

extern Menu D_8006E5B0;
extern char D_8006E5F8[];
extern char D_8006E60C[];
extern char D_8006E624[];
extern char D_8006E638[];
extern s16 D_8012B548;

void func_80042710(void);
void func_8004F6C4(s32, void (*)(void));
void func_80059098(s32);
void func_8005DC4C(s32, s32, s32, s32, s32);
void func_80060D2C(s32, s32);
void func_8005762C(DRAWENV *, s32, s32, s32, s32);
void func_800576E0(void *, s32, s32, s32, s32);

s32 func_8002AF98(void) {
    Menu menu;
    RECT rect;
    s32 i;
    s32 mode;

    menu = D_8006E5B0;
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
    func_8004AD28(0xB8, 0x18, D_8006E5F8, 0);
    func_8004AD28(0xA8, 0xD8, D_8006E60C, 0);
    func_8004AD28(0xA8, 0xE0, D_8006E624, 0);
    func_8004AD28(0xA0, D_8012B548 * 0x10 + 0x30, D_8006E638, 1);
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
