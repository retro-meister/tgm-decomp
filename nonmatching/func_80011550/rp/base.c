#include "game.h"

typedef struct {
    u8 active;
    u8 arg;
    u8 pad_02[0x40A];
    PlayerState *owner;
} Channel;

typedef struct {
    POLY_FT4 poly[2][2];
    POLY_FT4 poly2[2][2];
} IntroWork;

#define setUVWH(p, _u0, _v0, _w, _h) ((p)->u0 = (p)->u2 = (_u0), (p)->v0 = (p)->v1 = (_v0), (p)->u1 = (p)->u3 = (_u0) + (_w), (p)->v2 = (p)->v3 = (_v0) + (_h))

extern u8 *D_80179768;
extern u16 D_8017976C;
extern s32 D_80179778;
extern s32 D_801C42A8;
extern u8 D_8012B030[];
extern s16 D_80124950[22][12];
extern POLY_FT4 D_8012AF70[2][2];
extern u8 D_800721DE[];
extern s32 D_80072C84[];
extern u32 D_801859A0;
extern u8 D_80176930;
extern s32 D_80172328[6][2];

s32 func_80018F7C(PlayerState *p, s16 x, s16 y, s16 rot);
s32 func_8001910C(PlayerState *p, s16 x, s16 y, s16 rot);
void func_80019470(PlayerState *p);
s32 func_8001965C(PlayerState *p, s32 pad);
void func_80019740(PlayerState *p);
s32 func_8001A040(PlayerState *p);
void func_8001A320(PlayerState *p);
s32 func_8001A374(PlayerState *p);
void func_8001A3E0(PlayerState *p);
void func_8001A5A8(PlayerState *p);
void func_8001A664(PlayerState *p);
void func_8001A6E4(PlayerState *p, u8 col, u8 row, u32 lines);
void func_8001A834(PlayerState *p);
void func_8002EF7C(void);
void func_8002F078(void);
void func_8003EEA8(s16 arg0);
void func_80048ECC(u8 arg0);
Channel *func_8004ED18(void);
void func_8005018C(u8 *ot, void *prim);
u16 func_80051DCC(s32 arg0);
Unk594 *func_80051E80(s32 arg0);
u8 func_80051EB4(PlayerState *p);
s32 func_80051F98(Unk594 *s, PlayerState *p);
void func_80053228(PlayerState *p);
void func_80055EEC(void *dst, s32 c, s32 n);

#define SOUND_CLEAR_800() do { D_801C005C &= ~0x800; } while (0)

void rp(PlayerState *p) {
    s32 i;
    s32 j;
    s32 k;
    s32 key;
    switch (p->unk_24) {
    case 0:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        k = D_801C1208;
        if (!(k & 3)) {
            if (!(k & 0x100)) {
                SOUND_CLEAR_800();
                key = 1;
                p->unk_28 = key;
            } else {
                key = 1;
                p->unk_28 = key;
            }
            if (--p->unk_28 == 0) {
                p->unk_28 = 0xF0;
                i = p->unk_34;
                p->unk_25++;
                func_800588D0(&D_8012AF70[i][0]);
                func_8005881C(&D_8012AF70[i][0], 0);
                if (D_801C1208 & 0x100) {
                    j = 0xB;
                    if (p->unk_34 != 0) {
                        j = 0xD8;
                    }
                } else if (D_801C1208 & 8) {
                    j = 0xB;
                    if (p->unk_34 != 0) {
                        j = 0xD8;
                    }
                } else {
                    j = 0x72;
                }
                setXY4(&D_8012AF70[i][0], j, 0x72, j + 0x5D, 0x72, j, 0x7E, j + 0x5D, 0x7E);
                setUV4(&D_8012AF70[i][0], 0x70, 0x6E, 0xCD, 0x6E, 0x70, 0x7A, 0xCD, 0x7A);
                setRGB0(&D_8012AF70[i][0], 0x80, 0x80, 0x80);
                D_8012AF70[i][0].tpage = func_80051DCC(0);
                D_8012AF70[i][0].clut = 0x43E;
                D_8012AF70[i][1] = D_8012AF70[i][0];
                p->flags |= 0x80000;
                func_8001A5A8(p);
            }
        }
        break;
    }
}
