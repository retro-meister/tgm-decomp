#include "game.h"
#include "gtemac.h"
#include "psyq.h"

typedef struct {
    union {
        u32 raw;
        u16 p[2];
    } u;
    u32 pad;
} PadSlot;
extern u16 D_801C212A;
extern PadSlot D_801C2140;
extern u16 D_801C42C8[2];
extern u16 D_801859A4[2];
extern u16 D_801C1210;
extern u16 D_801C1212;
extern u16 D_80172248;
extern volatile u16 D_80172358;
void func_8006DDC4(void);
void func_8001E8DC(void);
typedef struct {
    u8 disp[0x14];
    u8 draw[0x5C];
    u32 ot[0x41A];
} DB;
extern DB *D_80179768;
void func_800598C8(void *disp);
void func_800596FC(void *draw);
void func_8005968C(u32 *ot);
void func_80059584(u32 *ot, s32 n);
void func_80059098(s32 arg0);
extern s32 D_80176920;
extern s32 D_80176934;
extern u16 D_801C5C10[4];
u32 func_8006DB64(s32 port);
typedef struct {
    POLY_F4 f4[4];
    s16 count;
    s16 top;
    s16 hit;
} Flash;
typedef struct {
    u8 active;
    u8 type;
    s16 timer;
    s16 count;
    s16 col;
    u8 step;
    u8 pad_09[3];
    Flash w;
    u8 pad_74[0x398];
    PlayerState *player;
} PlayerTask;
void func_80019FD0(PlayerState *p);
s32 func_80049E64(PlayerTask *task);
s32 func_80049F24(PlayerState *p);
s32 func_80049FD8(PlayerState *p);
void func_8004EDBC(PlayerTask *task);
void func_800589C0(POLY_F4 *p);
void func_80060C3C(PlayerState *p);
void func_80060CCC(PlayerState *p);
typedef struct {
    s16 unk_00;
    s16 unk_02;
    s32 unk_04;
    u8 pad_08[0x04];
    s32 unk_0C;
    u8 pad_10[0x38];
    u16 state[8];
    s16 timer[8];
} Process_2;
typedef struct {
    u8 region;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 pad_07;
    s32 unk_08;
    u8 pad_0C[0x02];
    u8 unk_0E[2];
} SysConfig_2;
typedef struct {
    u8 flags;
    u8 unk_01;
    s16 unk_02;
    u8 coins[2];
    u8 credits[2];
    u8 unk_08;
    u8 unk_09;
    s16 unk_0A;
    s16 unk_0C;
} CoinState_2;
typedef struct {
    s32 unk_00;
    u8 pad_04[0x10];
    s32 unk_14;
} SceneState_2;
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
} DB_2;
extern u8 D_80172376;
extern u8 D_801C5BB0;
void func_80059000(s32);
void func_800419F0(void);
void func_8003FD40(void);
void func_8003FD88(void);
void func_8006DD60(s32);
void func_8006DD90(s32);
void func_8003EDF4(s32);
void func_800513CC(void);
void func_80051370(void);
void func_800396E4(void);
void func_8005DC4C(s32, s32, s32, s32, s32);
void func_80060D2C(s32, s32);
void func_8005762C(DRAWENV *, s32, s32, s32, s32);
void func_800576E0(void *, s32, s32, s32, s32);
void func_80051D44(void);
void func_80044630(s32);
void func_80020DCC(void);
void func_800325D0(void);
void func_8004F6C4(s32, void (*)(void));
void func_8004F808(void (*)(void));
void func_8004F724(s32);
#define COIN_FLAGS (*(volatile u8 *)&(*(CoinState_2 *)&D_80172378).flags)
#define SET_SCREEN(w, cx)                                                  \
    func_80059098(0);                                                      \
    func_8005DC4C(w, 0xF0, 0, 0, 0);                                       \
    func_80060D2C(cx, 0x80);                                               \
    func_8005762C(&((DB_2 *)0x801E8000)[0].draw, 0, 0, w, 0xF0);             \
    func_800576E0(&((DB_2 *)0x801E8000)[0].disp, 0, 0xF0, w, 0xF0);          \
    func_8005762C(&((DB_2 *)0x801E8000)[1].draw, 0, 0xF0, w, 0xF0);          \
    func_800576E0(&((DB_2 *)0x801E8000)[1].disp, 0, 0, w, 0xF0);             \
    ((DB_2 *)0x801E8000)[0].draw.isbg = ((DB_2 *)0x801E8000)[1].draw.isbg = 1; \
    ((DB_2 *)0x801E8000)[0].draw.dtd = ((DB_2 *)0x801E8000)[1].draw.dtd = 1
typedef struct {
    u16 x;
    u8 y;
    u8 attr;
    char *str;
} TextEntry;
void func_8004AD28(s32, s32, char *, s32);
typedef struct {
    u16 id;
    u8 unk_02;
    u8 unk_03;
    s32 unk_04;
} SpawnEntry;
extern SpawnEntry *D_800746B4[];
s32 func_8006DAD0(u32 *, s32, s32);
s32 func_8005610C(const char *a, const char *b, s32 n);
extern s32 D_801711D8;
extern s32 D_80179778;
extern s32 D_801C0150;
extern s32 D_801C42A8;
typedef struct {
    char s[5];
} Str5;
s32 func_8006DA14(void *buf, s32 size, s32 addr);
void func_80045088(void);

void func_80041C20(void);
void func_80041D6C(void);
u32 func_80041EAC(void);
void func_80042D98(void);
void func_80042E40(void);
void func_80042F88(void);
void func_800432BC(void);
void func_80043358(void);
void func_800434BC(void);
void func_80043618(void);

u16 D_8007421C[] = {
    0, 0x1000, 0x4000, 0x5000, 0x8000, 0x9000, 0xC000, 0xD000, 0x2000, 0x3000, 0x6000, 0x7000,
    0xA000, 0xB000, 0xE000, 0xF000, 0, 0x0080, 0x0010, 0x0090, 8, 0x0088, 0x0018, 0x0098, 0, 0x0040,
    0x0020, 0x0060, 2, 0x0042, 0x0022, 0x0062,
};

u8 D_8007425C[2][4] = { { 0, 0, 0, 0 }, { 0, 1, 0, 0 } };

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
        D_801C1210 = (*(PadSlot (*)[4])&D_801C2128)[0].u.p[0];
    } else {
        D_801C1210 = 0;
    }

    if ((*(PadSlot (*)[4])&D_801C2128)[0].u.p[1] == (*(PadSlot (*)[4])&D_801C2128)[1].u.p[1]) {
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

void func_80041C20(void) {
    Thread *t;
    for (t = THREADS; t < &THREADS[3]; t++) {
        if (t->flags == 1) {
            if (--t->timer == 0) {
                t->flags = 2;
            }
        }
    }
}

void func_80041C88(void) {
    DB *prev;

    if (D_8017688C == 2) {
        D_8017688C = 1;
    }
    if (D_801859A0 & 4) {
        D_8017688C = 1;
    }
    if (D_8017688C) {
        func_80041D6C();
        return;
    }
    prev = D_80179768;
    D_80179770 ^= 1;
    D_80179768 = &((DB *)0x801E8000)[D_80179770];
    func_800598C8(D_80179768->disp);
    func_800596FC(D_80179768->draw);
    func_8005968C(&prev->ot[0x419]);
    func_80059584(D_80179768->ot, 0x41A);
}

void func_80041D6C(void) {
    DB *prev;

    prev = D_80179768;
    D_80179770 ^= 1;
    D_80179768 = &((DB *)0x801E8000)[D_80179770];
    while (D_8017688C == 1) {
        if (D_801C2120[0] & 0x800) {
            D_801C2120[1] = 0;
            D_801C2128[1] = 0;
            D_801C2120[0] = 0;
            D_801C2128[0] = 0;
            D_8017688C = 2;
        }
        if (!(D_801859A0 & 4)) {
            D_8017688C = 0;
        }
        func_800598C8(D_80179768->disp);
        func_800596FC(D_80179768->draw);
        func_8005968C(&prev->ot[0x419]);
        func_80059584(D_80179768->ot, 0x41A);
        func_80059098(0);
        func_8006289C(0);
    }
}

u32 func_80041EAC(void) {
    u16 p1;
    u16 p2;
    u32 b1;
    u32 b2;
    u32 test;
    u32 jamma;
    u32 j1;
    u32 j2;
    u32 res;
    s32 sw;

    p1 = func_8006DB64(1);
    p2 = func_8006DB64(2);
    b1 = (func_8006DB64(3) >> 4) & 7;
    b2 = (func_8006DB64(4) >> 4) & 7;
    test = func_8006DCC8();
    jamma = (~*(u16 *)0x1FB40010 & 0x37) | ((s32)(~*(s16 *)0x1FB40020 & 0x4000) >> 8);
    j1 = jamma & 7;
    j2 = jamma >> 4;
    res = (D_8007421C[p2 & 0xF] | (D_8007421C + 16)[(p2 >> 4) & 7]) | (D_8007421C + 24)[b2 | j2] | ((p2 << 2) & 0x800) | ((test << 8) & 0x100);
    res <<= 16;
    res |= (D_8007421C[p1 & 0xF] | (D_8007421C + 16)[(p1 >> 4) & 7]) | (D_8007421C + 24)[b1 | j1] | ((p1 << 2) & 0x800) | ((test << 8) & 0x100);
    D_801C5C10[3] = 0;
    D_801C5C10[2] = 0;
    D_801C5C10[1] = 0;
    D_801C5C10[0] = 0;
    if (D_801859A0 & 0xA) {
        sw = func_8006DCC8();
        D_80176934 = sw;
        if (~D_80176920 & sw & 0x20) {
            D_801859A0 ^= 4;
        }
        D_80176920 = sw;
    }
    return res;
}

void func_80042080(PlayerTask *task) {
    PlayerState *p = task->player;
    PlayerState *other = p->other;
    Flash *w = &task->w;
    POLY_F4 *f;
    POLY_F4 *f2;
    s32 i;
    s32 k;
    s32 z0;
    s32 z1;

    if (func_80049E64(task) != 0) {
        return;
    }

    switch (task->step) {
    case 0:
        w->hit = 0;
        task->step++;
        break;
    case 1:
        func_80019FD0(p);
        if (!(p->flags & 0x20) && p->unk_AB == 0) {
            if (func_80049FD8(other)) {
                w->hit = 1;
            }
            if (func_80049F24(other)) {
                p->flags |= 0x2000000;
            } else {
                p->unk_AB = 4;
                p->flags |= 0x2000;
                if (w->hit == 0) {
                    p->flags |= 8;
                    task->step += 2;
                } else {
                    task->step++;
                }
            }
        }
        break;
    case 2:
        if (p->unk_25 == 100) {
            p->flags |= 8;
            task->step++;
        }
        break;
    case 3:
        p->flags &= ~0x2000000;
        w->count = 0;
        for (i = 1; i < 21; i++) {
            for (k = 1; k < 11; k++) {
                if (p->field[i][k] & 0xF) {
                    w->count = i;
                }
            }
        }
        w->top = w->count / 2;
        w->count -= w->top;
        w->top++;
        task->count = 60;
        task->col = 1;
        for (k = 1; k < 11; k++) {
            p->field[21][k] = 0;
        }
        if (w->count <= 0) {
            task->step = 7;
            break;
        }
        for (i = 0; i < 4; i++) {
            func_800589C0(&w->f4[i]);
            if (i & 1) {
                w->f4[i].r0 = 250;
                w->f4[i].g0 = 250;
                w->f4[i].b0 = 250;
            } else {
                w->f4[i].r0 = 0;
                w->f4[i].g0 = 0;
                w->f4[i].b0 = 250;
            }
        }
        task->step++;
        break;
    case 4:
        func_80060C3C(p);
        func_80060CCC(p);
        D_80185BC8 += 0;
        k = D_80179770;
        D_80185BC8->vz = 5;
        D_80185BC8->vy = w->top * 14;
        D_80185BC8->vx = -70;
        gte_ldv0(D_80185BC8);
        gte_rtps();
        f = &w->f4[k];
        gte_stsxy(&f->x0);
        f2 = &w->f4[k + 2];
        gte_stsxy(&f2->x2);
        gte_stszotz(&z0);
        D_80185BC8->vx = 70;
        gte_ldv0(D_80185BC8);
        gte_rtps();
        gte_stsxy(&f->x1);
        D_80185BC8->vy += w->count * 14;
        gte_ldv0(D_80185BC8);
        gte_rtps();
        gte_stsxy(&f->x2);
        gte_stsxy(&f2->x0);
        gte_stszotz(&z1);
        D_80185BC8->vx = -70;
        gte_ldv0(D_80185BC8);
        gte_rtps();
        gte_stsxy(&f2->x1);
        z1 = (z1 + z0) / 2;
        func_80058768(&(*(u32 * *)&D_80179768)[z1 / 4 + 0x1C], f);
        func_80058768(&(*(u32 * *)&D_80179768)[z1 / 4 + 0x1C], f2);
        if (task->count < 40 && (task->count & 1)) {
            if (task->col == 1) {
                func_8003F028(0, 16, -1);
            }
            z0 = task->col;
            for (k = w->top + w->count - 1; k >= w->top; k--) {
                if ((u32)(z0 - 1) < 10 && (p->field[k][z0] & 0xF)) {
                    p->field[k][z0] = (p->field[k][z0] & ~0xF0) | 0x10;
                }
                if ((u32)(z0 - 4) < 10 && (p->field[k][z0 - 3] & 0xF)) {
                    p->field[k][z0 - 3] = 0;
                }
                if (k & 1) {
                    z0--;
                }
            }
            task->col++;
        }
        if (--task->count < -19) {
            task->step++;
        }
        break;
    case 5:
        task->step++;
        for (i = w->count; i != 0; i--) {
            for (k = 1; k < 11; k++) {
                p->field[i + w->top - 1][k] = 0;
            }
        }
        task->timer = 50;
        break;
    case 6:
        if (--task->timer == 0) {
            task->step++;
        }
        break;
    case 7:
        p->flags &= ~8;
        w->hit = 0;
        p->unk_AB = 0;
        func_8004EDBC(task);
        break;
    }
}

u32 D_80074264[] = {
    5242978, (u32)" T E T R I S   T H E   G R A N D  M A S T E R ", 6815937,
    (u32)"    9 8 0 7 1 0    ", 8388802, (u32)"     J A P A N     ", 65535, 0,
};

u32 D_80074284[] = {
    5242978, (u32)" T E T R I S   T H E   G R A N D  M A S T E R ", 6815937,
    (u32)"    9 8 0 7 1 0    ", 8388802, (u32)"     J A P A N     ", 9437377,
    (u32)"   P U B   V E R   ", 65535, 0,
};

u32 D_800742AC[] = {
    2097256, (u32)"                WARNING                    ", 4194408,
    (u32)"This game is for use in Japan only.        ", 5242984,
    (u32)"Sales, export or operation outside this    ", 6291560,
    (u32)"country may be construed as copyright      ", 7340136,
    (u32)"and trademark infringement and is strictly ", 8388712,
    (u32)"prohibited.                                ", 9437288,
    (u32)"Violators are subject to severe penalties  ", 10485864,
    (u32)"and will be prosecuted to the full extent  ", 11534440,
    (u32)"of the law.                                ", 65535, 0,
};

u32 D_800742FC[] = {
    38797410, (u32)" T E T R I S   T H E   G R A N D  M A S T E R ", 40370369,
    (u32)"    9 8 0 7 1 0    ", 41943236, (u32)"       U S A       ", 65535, 0,
};

u32 D_8007431C[] = {
    38797410, (u32)" T E T R I S   T H E   G R A N D  M A S T E R ", 40370369,
    (u32)"    9 8 0 7 1 0    ", 41943236, (u32)"       U S A       ", 42991809,
    (u32)"   P U B   V E R   ", 65535, 0,
};

u32 D_80074344[] = {
    35651688, (u32)"                WARNING                   ", 37748840,
    (u32)"This game is for use in the United States ", 38797416,
    (u32)"of America and Canada only.               ", 39845992,
    (u32)"Sales, export or operation outside these  ", 40894568,
    (u32)"countries may be construed as copyright   ", 41943144,
    (u32)"and trademark infringement and is strictly", 42991720,
    (u32)"prohibited.                               ", 44040296,
    (u32)"Violators are subject to severe penalties ", 45088872,
    (u32)"and will be prosecuted to the full extent ", 46137448,
    (u32)"of the law.                               ", 65535, 0,
};

u32 D_8007439C[] = {
    22020194, (u32)" T E T R I S   T H E   G R A N D  M A S T E R ", 23593153,
    (u32)"    9 8 0 7 1 0    ", 25166019, (u32)"      A S I A      ", 65535, 0,
};

u32 D_800743BC[] = {
    18874472, (u32)"                WARNING                   ", 20971624,
    (u32)"This game is for use in the south-east    ", 22020200,
    (u32)"Asian countries only.                     ", 23068776,
    (u32)"Sales, export or operation outside these  ", 24117352,
    (u32)"countries may be construed as copyright   ", 25165928,
    (u32)"and trademark infringement and is strictly", 26214504,
    (u32)"prohibited.                               ", 27263080,
    (u32)"Violators are subject to severe penalties", 28311656,
    (u32)"and will be prosecuted to the full extent ", 29360232,
    (u32)"of the law.                               ", 65535, 0,
};

u32 D_80074414[] = {
    72351842, (u32)" T E T R I S   T H E   G R A N D  M A S T E R ", 73924801,
    (u32)"    9 8 0 7 1 0    ", 75497667, (u32)"      E U R O      ", 65535, 0,
};

u32 D_80074434[] = {
    69206120, (u32)"                WARNING                    ", 71303272,
    (u32)"This game is for use in all countries      ", 72351848,
    (u32)"excluding the Western Hemisphere countries,", 73400424,
    (u32)"Japan and south-east Asian countries.      ", 74449000,
    (u32)"Sales, export or operation outside these   ", 75497576,
    (u32)"countries may be construed as copyright    ", 76546152,
    (u32)"and trademark infringement and is strictly ", 77594728,
    (u32)"prohibited.                                ", 78643304,
    (u32)"Violators are subject to severe penalties  ", 79691880,
    (u32)"and will be prosecuted to the full extent  ", 80740456,
    (u32)"of the law.                                ", 65535, 0,
};

u32 D_80074494[] = {
    105906274, (u32)" T E T R I S   T H E   G R A N D  M A S T E R ", 107479233,
    (u32)"    9 8 0 7 1 0    ", 109052095, (u32)"  H I S P A N I C  ", 65535, 0,
};

u32 D_800744B4[] = {
    102760552, (u32)"                WARNING                 ", 104857672,
    (u32)"This game is for use in the Western Hemisphere", 105906248,
    (u32)"countries except the United States of America,", 106954824,
    (u32)"Canada, and the Federative Republic of Brazil.", 108003400,
    (u32)"Sales, export or operation outside these      ", 109051976,
    (u32)"countries may be construed as copyright and   ", 110100552,
    (u32)"trademark infringement and is strictly        ", 111149128,
    (u32)"prohibited.                                   ", 112197704,
    (u32)"Violators are subject to severe penalties and ", 113246280,
    (u32)"will be prosecuted to the full extent of the  ", 114294856,
    (u32)"law.                                          ", 65535, 0,
};

u32 D_80074514[] = {
    55574626, (u32)" T E T R I S   T H E   G R A N D  M A S T E R ", 57147585,
    (u32)"    9 8 0 7 1 0    ", 58720449, (u32)"    B R A Z I L    ", 65535, 0,
};

u32 D_80074534[] = {
    52428904, (u32)"                WARNING                   ", 54526056,
    (u32)"This game is for use in the Federative    ", 55574632,
    (u32)"Republic of Brazil only.                  ", 56623208,
    (u32)"Sales, export or operation outside this   ", 57671784,
    (u32)"country may be construed as copyright and ", 58720360,
    (u32)"trademark infringement and is strictly    ", 59768936,
    (u32)"prohibited.                               ", 60817512,
    (u32)"Violators are subject to severe penalties ", 61866088,
    (u32)"and will be prosecuted to the full extent ", 62914664,
    (u32)"of the law.                               ", 65535, 0,
};

u32 D_8007458C[] = {
    72351842, (u32)" T E T R I S   T H E   G R A N D  M A S T E R ", 73924801,
    (u32)"    9 8 0 7 1 0    ", 75497665, (u32)"    N I G A T A    ", 65535, 0,
};

u32 D_800745AC[] = {
    69206120, (u32)"                WARNING                    ", 71303272,
    (u32)"This game is for use in all countries      ", 72351848,
    (u32)"excluding the Western Hemisphere countries,", 73400424,
    (u32)"Japan and south-east Asian countries.      ", 74449000,
    (u32)"Sales, export or operation outside this    ", 75497576,
    (u32)"country may be construed as copyright      ", 76546152,
    (u32)"and trademark infringement and is strictly ", 77594728,
    (u32)"prohibited.                                ", 78643304,
    (u32)"Violators are subject to severe penalties  ", 79691880,
    (u32)"and will be prosecuted to the full extent  ", 80740456,
    (u32)"of the law.                                ", 65535, 0,
};

u32 D_8007460C[] = {
    72351842, (u32)" T E T R I S   T H E   G R A N D  M A S T E R ", 73924801,
    (u32)"    9 8 0 7 1 0    ", 75497664, (u32)"   O D A W A R A   ", 65535, 0,
};

u32 D_8007462C[] = {
    69206120, (u32)"                WARNING                    ", 71303272,
    (u32)"This game is for use in all countries      ", 72351848,
    (u32)"excluding the Western Hemisphere countries,", 73400424,
    (u32)"Japan and south-east Asian countries.      ", 74449000,
    (u32)"Sales, export or operation outside this    ", 75497576,
    (u32)"country may be construed as copyright      ", 76546152,
    (u32)"and trademark infringement and is strictly ", 77594728,
    (u32)"prohibited.                                ", 78643304,
    (u32)"Violators are subject to severe penalties  ", 79691880,
    (u32)"and will be prosecuted to the full extent  ", 80740456,
    (u32)"of the law.                                ", 65535, 0,
};

TextEntry *D_8007468C[2][8] = {
    {
        D_80074264, D_800742FC, D_8007439C, D_80074414, D_80074494, D_80074514, D_8007458C,
        D_8007460C,
    },
    {
        D_80074284, D_8007431C, D_800742AC, D_80074344, D_800743BC, D_80074434, D_800744B4,
        D_80074534,
    },
};

void *D_800746CC[] = { D_800745AC, D_8007462C };

void func_80042710(void) {
    s32 i;
    u32 sel;

    func_80059000(0);
    (*(Process_2 * *)&D_801711D4)->state[0] = 0;
    while (1) {
        func_800419F0();
        switch ((*(Process_2 * *)&D_801711D4)->state[0]) {
        case 0:
            func_8003FD40();
            if ((D_801859A0 & 1) && (D_801C2128[1] & 0x80)) {
                D_801859A0 |= 0x10;
            } else {
                D_801859A0 &= ~0x10;
            }
            if ((D_801859A0 & 1) && (D_801C2128[0] & 0x80)) {
                D_801859A0 |= 8;
            } else {
                D_801859A0 &= ~8;
            }
            (*(CoinState_2 *)&D_80172378).flags = (*(CoinState_2 *)&D_80172378).unk_01 = (*(CoinState_2 *)&D_80172378).unk_02 = (*(CoinState_2 *)&D_80172378).coins[0] =
                (*(CoinState_2 *)&D_80172378).coins[1] = (*(CoinState_2 *)&D_80172378).credits[0] = (*(CoinState_2 *)&D_80172378).credits[1] =
                    (*(CoinState_2 *)&D_80172378).unk_0C = 0;
            func_8003FD88();
            D_801859F0 = 0xE0;
            D_801C1204 = 0;
            func_80042F88();
            sel = D_801859F0;
            (*(SysConfig_2 *)&D_801C0068).unk_0E[0] = D_8007425C[0][(sel >> 8) & 3];
            (*(SysConfig_2 *)&D_801C0068).unk_0E[1] = D_8007425C[1][(sel >> 8) & 3];
            if ((sel & 0x1F) == 0x11) {
                (*(CoinState_2 *)&D_80172378).flags = COIN_FLAGS | 3;
                func_8006DD90(2);
                func_8006DD90(0x20);
            } else if (((sel >> 8) & 3) == 2) {
                (*(CoinState_2 *)&D_80172378).flags = COIN_FLAGS | 2;
                func_8006DD60(2);
                func_8006DD90(0x20);
            } else {
                func_8006DD60(2);
                func_8006DD60(0x20);
            }
            func_8003EDF4(((D_801859F0 & 0x80) >> 7) ? 0x3001 : 0x3000);
            (*(SysConfig_2 *)&D_801C0068).unk_02 = 0;
            (*(SysConfig_2 *)&D_801C0068).unk_03 = 1;
            (*(SysConfig_2 *)&D_801C0068).unk_06 = 0;
            D_801C005C = 0x800;
            D_801C1208 = 0x800;
            (*(SysConfig_2 *)&D_801C0068).unk_08 = 0;
            (*(SceneState_2 *)&D_80172300).unk_14 = 0;
            D_80172376 = 0;
            (*(SceneState_2 *)&D_80172300).unk_00 = 0;
            D_801C5BB0 = 0;
            func_800513CC();
            func_80051370();
            func_800396E4();
            (*(Process_2 * *)&D_801711D4)->state[0]++;
            ((DRAWENV *)0x801E8014)->r0 = 0;
            ((DRAWENV *)0x801E8014)->g0 = 0;
            ((DRAWENV *)0x801E8014)->b0 = 0;
            ((DRAWENV *)0x801E90EC)->r0 = 0;
            ((DRAWENV *)0x801E90EC)->g0 = 0;
            ((DRAWENV *)0x801E90EC)->b0 = 0;
            break;
        case 1:
            ((DRAWENV *)0x801E8014)->r0 = 0;
            ((DRAWENV *)0x801E8014)->g0 = 0;
            ((DRAWENV *)0x801E8014)->b0 = 0;
            ((DRAWENV *)0x801E90EC)->r0 = 0;
            ((DRAWENV *)0x801E90EC)->g0 = 0;
            ((DRAWENV *)0x801E90EC)->b0 = 0;
            (*(Process_2 * *)&D_801711D4)->state[0]++;
            (*(Process_2 * *)&D_801711D4)->timer[0] = 0xF0;
            func_800432BC();
            for (i = 1; i < 8; i++) {
                (*(Process_2 * *)&D_801711D4)->state[i] = 0;
                (*(Process_2 * *)&D_801711D4)->timer[i] = 0;
            }
            (*(Process_2 * *)&D_801711D4)->timer[1] = 0xB4;
            break;
        case 2:
            switch ((*(Process_2 * *)&D_801711D4)->state[1]) {
            case 0:
                (*(Process_2 * *)&D_801711D4)->state[1]++;
                SET_SCREEN(0x200, 0x100);
                break;
            case 1:
            case 2:
            case 3:
                (*(Process_2 * *)&D_801711D4)->state[1]++;
                break;
            case 4:
                (*(Process_2 * *)&D_801711D4)->state[1] = 10;
                func_80059000(1);
                break;
            case 10:
                func_80042D98();
                if (D_801C2120[0] | D_801C2120[1]) {
                    (*(Process_2 * *)&D_801711D4)->timer[1] = 0xB4;
                    (*(Process_2 * *)&D_801711D4)->state[1]++;
                } else if (--(*(Process_2 * *)&D_801711D4)->timer[1] == 0) {
                    (*(Process_2 * *)&D_801711D4)->timer[1] = 0xB4;
                    (*(Process_2 * *)&D_801711D4)->state[1]++;
                }
                break;
            case 11:
                func_80042E40();
                if (D_801C2120[0] | D_801C2120[1]) {
                    (*(Process_2 * *)&D_801711D4)->state[1] = 0;
                    (*(Process_2 * *)&D_801711D4)->timer[1] = 0;
                    (*(Process_2 * *)&D_801711D4)->state[0]++;
                    SET_SCREEN(0x140, 0xA0);
                } else if (--(*(Process_2 * *)&D_801711D4)->timer[1] == 0) {
                    (*(Process_2 * *)&D_801711D4)->state[1] = 0;
                    (*(Process_2 * *)&D_801711D4)->timer[1] = 0;
                    (*(Process_2 * *)&D_801711D4)->state[0]++;
                    SET_SCREEN(0x140, 0xA0);
                }
                break;
            }
            break;
        case 3:
            func_80043358();
            func_80051D44();
            func_80044630(0);
            func_80044630(2);
            ((DRAWENV *)0x801E8014)->r0 = 0;
            ((DRAWENV *)0x801E8014)->g0 = 0;
            ((DRAWENV *)0x801E8014)->b0 = 0;
            ((DRAWENV *)0x801E90EC)->r0 = 0;
            ((DRAWENV *)0x801E90EC)->g0 = 0;
            ((DRAWENV *)0x801E90EC)->b0 = 0;
            (*(SysConfig_2 *)&D_801C0068).unk_06 = 1;
            (*(Process_2 * *)&D_801711D4)->state[0] = 0;
            func_8004F6C4(1, func_80020DCC);
            func_8004F808(func_800325D0);
            break;
        }
        func_8004F724(1);
    }
}

void func_80042D98(void) {
    TextEntry *e;

    e = *(D_8007468C[0] + D_801C0068.region);
    if (*(u8 *)0x1FBFFFFE & 1) {
        e = *(D_8007468C[1] + D_801C0068.region);
    }
    while (e->x != 0xFFFF) {
        func_8004AD28(e->x, e->y, e->str, e->attr & 0xF);
        e++;
    }
}

void func_80042E40(void) {
    SpawnEntry *e;

    for (e = D_800746B4[D_801C0068.region]; e->id != 0xFFFF; e++) {
        func_8004AD28((u16)e->id, (u8)e->unk_02, e->unk_04, e->unk_03 & 0xF);
    }
}

void func_80042ED0(void) {
    if (D_801C0068.region == 1 || D_801C0068.region == 3) {
        D_801859F0 = 0xE9;
    } else {
        D_801859F0 = 0xE0;
    }
    D_801C1204 = 0;
    func_80043618();
}

void func_80042F24(void) {
    u32 *buf = (u32 *)0x1F800000;
    s32 i;
    D_801C0068.unk_12 = 1;
    for (i = 0; i < 0x200; i++) {
        func_8006DAD0(buf, 4, i * 4);
    }
    D_801C0068.unk_12 = 0;
}

static inline void reset_nv(void) {
    if (D_801C0068.region == 1 || D_801C0068.region == 3) {
        D_801859F0 = 0xE9;
    } else {
        D_801859F0 = 0xE0;
    }
    D_801C1204 = 0;
    func_80043618();
}

void func_80042F88(void) {
    u32 i;
    s32 *buf;
    char *id;

    i = 0;
    buf = (s32 *)0x1F800000;
    D_801C0068.unk_12 = 1;
    while (1) {
        id = (char *)&buf[14];
        func_8006DAD0(id, 8, 0);
        if (func_8005610C(id, (char *)&buf[15], 4) == 0) {
            if (func_8005610C(id, (char *)0x1FBFFFF8, 4) != 0) {
                reset_nv();
            }
            break;
        }
        if (++i >= 100) {
            reset_nv();
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&((s16 *)buf)[0], 4, 8);
        if (((s16 *)buf)[0] == ((s16 *)buf)[1]) {
            D_801859F0 = ((s16 *)buf)[0];
            break;
        }
        if (++i >= 100) {
            D_801859F0 = 0xE0;
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&((s16 *)buf)[2], 4, 0xC);
        if ((u16)((s16 *)buf)[2] == (u16)((s16 *)buf)[3]) {
            D_801C1204 = ((s16 *)buf)[2];
            break;
        }
        if (++i >= 100) {
            D_801C1204 = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&buf[8], 8, 0x30);
        if (buf[8] == buf[9]) {
            D_80179474 = buf[8];
            break;
        }
        if (++i >= 100) {
            D_80179474 = func_80055F1C();
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&buf[10], 8, 0x40);
        if (buf[10] == buf[11]) {
            D_801711D8 = buf[10];
            break;
        }
        if (++i >= 100) {
            D_801711D8 = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&buf[12], 8, 0x38);
        if (buf[12] == buf[13]) {
            D_801C42A8 = buf[12];
            break;
        }
        if (++i >= 100) {
            D_801C42A8 = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&buf[10], 8, 0x50);
        if (buf[10] == buf[11]) {
            D_801C0150 = buf[10];
            break;
        }
        if (++i >= 100) {
            D_801C0150 = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&buf[12], 8, 0x48);
        if (buf[12] == buf[13]) {
            D_80179778 = buf[12];
            break;
        }
        if (++i >= 100) {
            D_80179778 = 0;
            break;
        }
    }

    func_800434BC();
    D_801C0068.unk_12 = 0;
}

void func_800432BC(void) {
    u32 retry = 0;
    u32 *buf = (u32 *)0x1F800000;

    D_801C0068.unk_12 = 1;
    for (;;) {
        func_8006DAD0(buf, 8, 0x30);
        if (buf[0] == buf[1]) {
            D_80179474 = buf[0];
            break;
        }
        if (++retry >= 100) {
            D_80179474 = func_80055F1C();
            break;
        }
    }
    D_801C0068.unk_12 = 0;
}

void func_80043358(void) {
    u32 i;
    s32 *buf;

    i = 0;
    buf = (s32 *)0x1F800000;
    D_801C0068.unk_12 = 1;
    while (1) {
        func_8006DAD0(&buf[0], 8, 0x40);
        if (buf[0] == buf[1]) {
            D_801711D8 = buf[0];
            break;
        }
        if (++i >= 100) {
            D_801711D8 = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&buf[2], 8, 0x38);
        if (buf[2] == buf[3]) {
            D_801C42A8 = buf[2];
            break;
        }
        if (++i >= 100) {
            D_801C42A8 = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&buf[0], 8, 0x50);
        if (buf[0] == buf[1]) {
            D_801C0150 = buf[0];
            break;
        }
        if (++i >= 100) {
            D_801C0150 = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&buf[2], 8, 0x48);
        if (buf[2] == buf[3]) {
            D_80179778 = buf[2];
            break;
        }
        if (++i >= 100) {
            D_80179778 = 0;
            break;
        }
    }

    func_800434BC();
    D_801C0068.unk_12 = 0;
}

void func_800434BC(void) {
    u32 i;
    s32 *buf;

    i = 0;
    buf = (s32 *)0x1F800000;
    D_801C0068.unk_12 = 1;
    while (1) {
        func_8006DAD0(&buf[0], 8, 0x10);
        if (buf[0] == buf[1]) {
            D_80172378.unk_10 = buf[0];
            break;
        }
        if (++i >= 10) {
            D_80172378.unk_10 = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&buf[2], 8, 0x18);
        if (buf[2] == buf[3]) {
            D_80172378.unk_14 = buf[2];
            break;
        }
        if (++i >= 10) {
            D_80172378.unk_14 = 0;
            break;
        }
    }

    i = 0;
    while (1) {
        func_8006DAD0(&buf[4], 8, 0x20);
        if (buf[4] == buf[5]) {
            D_80172378.unk_18 = buf[4];
            break;
        }
        if (++i >= 10) {
            D_80172378.unk_18 = 0;
            break;
        }
    }

    D_801C0068.unk_12 = 0;
}

void func_800435E0(void) {
    D_80172378.flags = D_80172378.unk_01 = D_80172378.state.both = D_80172378.coins[0] =
        D_80172378.coins[1] = D_80172378.credits[0] = D_80172378.credits[1] = D_80172378.unk_08 =
            D_80172378.unk_09 = D_80172378.unk_0A = D_80172378.timer.both = 0;
}

void func_80043618(void) {
    s32 zero;
    s32 i;
    s32 retry;
    char *buf;

    buf = (char *)0x1F800200;
    D_801C0068.unk_12 = 1;
    zero = 0;
    for (i = 0; i < 0x200; i++) {
        retry = 0;
        while (1) {
            if (func_8006DA14(&zero, 4, i * 4) == 4) {
                break;
            }
            if (++retry >= 10) {
                return;
            }
        }
    }
    strcpy(buf, (char *)0x1FBFFFF8);
    retry = 0;
    while (1) {
        if (func_8006DA14(buf, 4, 0) == 4) {
            break;
        }
        if (++retry >= 10) {
            return;
        }
    }
    retry = 0;
    while (1) {
        if (func_8006DA14(buf, 4, 4) == 4) {
            break;
        }
        if (++retry >= 10) {
            return;
        }
    }
    retry = 0;
    while (1) {
        if (func_8006DA14(&D_801859F0, 2, 8) == 2) {
            break;
        }
        if (++retry >= 10) {
            *(Str5 *)buf = *(Str5 *)"NGNG";
            func_8006DA14(buf, 4, 0);
            return;
        }
    }
    retry = 0;
    while (1) {
        if (func_8006DA14(&D_801859F0, 2, 0xA) == 2) {
            break;
        }
        if (++retry >= 10) {
            *(Str5 *)buf = *(Str5 *)"NGNG";
            func_8006DA14(buf, 4, 0);
            return;
        }
    }
    retry = 0;
    while (1) {
        if (func_8006DA14(&D_801C1204, 2, 0xC) == 2) {
            break;
        }
        if (++retry >= 10) {
            *(Str5 *)buf = *(Str5 *)"NGNG";
            func_8006DA14(buf, 4, 0);
            return;
        }
    }
    retry = 0;
    while (1) {
        if (func_8006DA14(&D_801C1204, 2, 0xE) == 2) {
            break;
        }
        if (++retry >= 10) {
            *(Str5 *)buf = *(Str5 *)"NGNG";
            func_8006DA14(buf, 4, 0);
            return;
        }
    }
    func_80044630(-1);
    func_80045088();
    D_80172378.unk_18 = 0;
    D_80172378.unk_14 = 0;
    D_80172378.unk_10 = 0;
    func_80020B34();
    D_801C0068.unk_12 = 0;
}
