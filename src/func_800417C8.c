#include "common.h"
#include "psyq.h"

typedef struct {
    RECT disp;
    RECT screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad0, pad1;
} DISPENV;

typedef struct {
    union {
        u32 raw;
        u16 p[2];
    } u;
    u32 pad;
} PadSlot;

typedef struct {
    s32 v[5];
} WidthTable;

extern const WidthTable D_8006F948;
extern u16 D_801C2120[2];
extern PadSlot D_801C2128[4];
extern u16 D_801C5C10[4];
extern u16 D_80172358;

void func_8006289C(s32);
DISPENV *func_800576E0(DISPENV *, s32, s32, s32, s32);
void func_800598C8(DISPENV *);

void func_800417C8(void) {
    s32 x = 0;
    s32 y = 0;
    s32 wi = 1;
    s32 hi = 1;
    DISPENV disp;
    WidthTable w_tbl = D_8006F948;
    s32 h_tbl[2] = { 480, 240 };

    func_8006289C(0);
    D_801C2128[0].u.p[0] = D_801C2128[1].u.p[0];
    do {
        if (D_801C2128[0].u.p[0] & 0x1000) {
            y -= 8;
        }
        if (D_801C2128[0].u.p[0] & 0x4000) {
            y += 8;
        }
        if (D_801C2128[0].u.p[0] & 0x8000) {
            x -= 8;
        }
        if (D_801C2128[0].u.p[0] & 0x2000) {
            x += 8;
        }
        if (D_801C2120[0] & 0x10) {
            wi = (wi + 1) % 5;
        }
        if (D_801C2120[0] & 0x40) {
            hi = (hi + 1) % 2;
        }
        x = (x < 0) ? 0 : ((x <= 1023 - w_tbl.v[wi]) ? x : 1023 - w_tbl.v[wi]);
        y = (y < 0) ? 0 : ((y <= 1023 - h_tbl[hi]) ? y : 1023 - h_tbl[hi]);
        func_800576E0(&disp, x, y, w_tbl.v[wi], h_tbl[hi]);
        func_8006289C(0);
        func_800598C8(&disp);
    } while (D_801C5C10[3] & 0x2000);
    D_80172358 = 1;
}
