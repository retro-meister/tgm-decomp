#include "common.h"

typedef struct {
    union {
        u32 raw;
        u16 p[2];
    } u;
    u32 pad;
} PadSlot;

extern u16 D_801C2120[2];
extern PadSlot D_801C2128[4];
extern u16 D_801C212A;
extern PadSlot D_801C2140;
extern u16 D_801C42C8[2];
extern u16 D_801859A4[2];
extern u16 D_801C1210;
extern u16 D_801C1212;
extern u16 D_80172248;
extern volatile u16 D_80172358;

u32 func_80041EAC(void);
void func_8006DDC4(void);
void func_8001E8DC(void);
void func_80041C20(void);

void func_80041A68(void) {
    PadSlot *p;
    PadSlot *q;

    p = &D_801C2140;
    p[0].u.raw = p[-1].u.raw;
    p[-1].u.raw = p[-2].u.raw;
    p[-2].u.raw = p[-3].u.raw;
    p[-3].u.raw = func_80041EAC() & 0xF9FAF9FA;
    q = p - 3;

    D_801C2120[0] = ~q[1].u.p[0] & p[-3].u.p[0];
    D_801C2120[1] = ~q[1].u.p[1] & q[0].u.p[1];
    D_801C42C8[0] = q[1].u.p[0] ^ p[-3].u.p[0];
    D_801C42C8[1] = q[1].u.p[1] ^ q[0].u.p[1];

    if (p[-3].u.p[0] == q[1].u.p[0]) {
        D_801859A4[0]++;
    } else {
        D_801859A4[0] = 0;
    }
    if (D_801859A4[0] == 0 || D_801859A4[0] >= 21) {
        D_801C1210 = D_801C2128[0].u.p[0];
    } else {
        D_801C1210 = 0;
    }

    if (D_801C2128[0].u.p[1] == D_801C2128[1].u.p[1]) {
        D_801859A4[1]++;
    } else {
        D_801859A4[1] = 0;
    }
    if (D_801859A4[1] == 0 || D_801859A4[1] >= 21) {
        D_801C1212 = D_801C212A;
    } else {
        D_801C1212 = 0;
    }

    D_80172248++;
    if (D_80172248 == 0) {
        func_8006DDC4();
    }
    func_8001E8DC();
    D_80172358++;
    if (D_80172358 == 0) {
    }
    func_80041C20();
}
