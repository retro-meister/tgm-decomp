#include "game.h"

typedef struct {
    RECT disp;
    RECT screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad0, pad1;
} DISPENV;

typedef struct {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    u32 dr_env[16];
} DRAWENV;

typedef struct {
    DISPENV disp;
    DRAWENV draw;
    u32 ot[0x41A];
} DB;

#define DB_BUF ((DB *)0x801E8000)

extern DB *D_80179768;
extern MATRIX D_800741FC;

void func_8006228C(s32);
void func_80058D1C(s32);
void func_8005DC4C(u16, u16, s32, s32, s32);
void func_8005E33C(void);
void func_8005FDC4(void);
void func_80060D2C(s32, s32);
void func_80060D4C(s32);
DRAWENV *func_8005762C(DRAWENV *, s32, s32, s32, s32);
DISPENV *func_800576E0(DISPENV *, s32, s32, s32, s32);
void func_80060CEC(s32, s32, s32);
void func_80060D0C(s32, s32, s32);
void func_80060C9C(MATRIX *);
void func_80059584(u32 *, s32);

void func_80040C68(s32 arg0, s32 arg1, s32 arg2) {
    MATRIX unused_mtx;
    RECT rect;
    s32 y;

    y = 0;
    if (arg1 != 480) {
        y = 240;
    }
    func_8006228C(0);
    func_80058D1C(0);
    func_8005DC4C(arg0, arg1, 0, 0, 0);
    func_8005E33C();
    func_8005FDC4();
    func_80060D2C(arg0 / 2, arg1 / 2 + 8);
    func_80060D4C(arg2);
    func_8005762C(&DB_BUF[0].draw, 0, 0, arg0, arg1);
    func_800576E0(&DB_BUF[0].disp, 0, y, arg0, arg1);
    func_8005762C(&DB_BUF[1].draw, 0, y, arg0, arg1);
    func_800576E0(&DB_BUF[1].disp, 0, 0, arg0, arg1);
    DB_BUF[0].draw.isbg = DB_BUF[1].draw.isbg = 1;
    DB_BUF[0].draw.dtd = DB_BUF[1].draw.dtd = 1;
    (&DB_BUF[0].draw)->r0 = 0;
    (&DB_BUF[0].draw)->g0 = 0;
    (&DB_BUF[0].draw)->b0 = 0;
    (&DB_BUF[1].draw)->r0 = 0;
    (&DB_BUF[1].draw)->g0 = 0;
    (&DB_BUF[1].draw)->b0 = 0;
    rect.x = 0;
    rect.y = 0;
    rect.w = 1024;
    rect.h = 512;
    ClearImage(&rect, 0, 0, 0);
    func_80060CEC(128, 128, 128);
    func_80060D0C(0, 0, 0);
    func_80060C9C(&D_800741FC);
    func_80059584(DB_BUF[0].ot, 0x41A);
    func_80059584(DB_BUF[1].ot, 0x41A);
    D_80179770 = 0;
    D_80179768 = &DB_BUF[0];
}
