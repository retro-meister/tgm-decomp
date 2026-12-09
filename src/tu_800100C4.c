#include "game.h"
#include "gtemac.h"
#include "psyq.h"

typedef struct {
    u8 pad_00[0x20];
    void *other;
    u8 unk_24;
    u8 unk_25;
    u8 pad_26[0x02];
    s16 unk_28;
    s16 unk_2A;
    u8 pad_2C[0x04];
    u32 flags;
    u8 unk_34;
    u8 unk_35;
    u8 unk_36;
    u8 unk_37;
    s16 unk_38;
    u8 pad_3A[0x04];
    s16 unk_3E;
    s32 seed;
    u8 unk_44[4];
    u8 unk_48[4];
    s32 unk_4C;
    s32 unk_50;
    u32 unk_54;
    u32 unk_58;
    u32 score;
    s16 unk_60;
    u16 unk_62;
    u16 grade;
    u16 unk_66;
    u8 unk_68;
    u8 pad_69[0x03];
    s32 unk_6C;
    u32 unk_70;
    s16 unk_74;
    s16 unk_76;
    s16 unk_78[4];
    s16 unk_80[4];
    s16 unk_88[4];
    s16 unk_90[4];
    s16 unk_98;
    s16 unk_9A;
    s16 unk_9C;
    u16 unk_9E;
    u8 pad_A0[0x02];
    s16 unk_A2;
    u8 pad_A4[0x02];
    s16 unk_A6;
    u16 unk_A8;
    u8 unk_AA;
    u8 unk_AB;
    u8 pad_AC[0x10];
    s16 field[22][12];
    s16 unk_2CC[8][10];
    u8 pad_36C[0x14];
    u32 bag_mask;
    s32 bag_count;
    s32 unk_388;
    s32 unk_38C;
    s32 unk_390;
    u8 pad_394[0x200];
    Unk594 *unk_594;
    s32 unk_598;
    s32 unk_59C;
    s32 unk_5A0;
    s16 unk_5A4;
    s16 unk_5A6;
} Player;
typedef struct Player_4 {
    u8 pad_00[0x20];
    struct Player_4 *other;
    s32 unk_24;
    u8 pad_28[0x08];
    u32 flags;
    u8 unk_34;
    u8 pad_35[0x43];
    s16 unk_78[4];
    s16 unk_80[4];
    s16 unk_88[4];
    s16 unk_90[4];
    u8 pad_98[0x24];
    s16 field[22][12];
    u8 pad_2CC[0x2DC];
} Player_4;
void func_8001026C(Player *p);
extern u8 D_8012B030[];
s32 func_8002A544(s16 grade);
void func_80048ECC(u8 arg0);
typedef struct {
    u8 pad_00[0x13];
    u8 unk_13;
} Sub594;
typedef struct {
    u8 pad_00[0x34];
    u8 unk_34;
    u8 unk_35;
    u8 pad_36[0x02];
    s16 unk_38;
    u8 pad_3A[0x04];
    s16 unk_3E;
    u8 pad_40[0x0C];
    s32 unk_4C;
    s32 unk_50;
    s32 unk_54;
    s32 unk_58;
    u32 score;
    s16 unk_60;
    s16 unk_62;
    s16 grade;
    s16 unk_66;
    u8 unk_68;
    u8 pad_69[0x03];
    s32 unk_6C;
    s32 unk_70;
    s16 unk_74;
    s16 unk_76;
    s16 unk_78[4];
    s16 unk_80[4];
    s16 unk_88[4];
    s16 unk_90[4];
    s16 unk_98;
    s16 unk_9A;
    s16 unk_9C;
    u8 pad_9E[0x0A];
    s16 unk_A8;
    u8 unk_AA;
    u8 unk_AB;
    u8 pad_AC[0x10];
    s16 field[22][12];
    s16 unk_2CC[8][10];
    u8 pad_36C[0x1C];
    s32 unk_388;
    s32 unk_38C;
    s32 unk_390;
    u8 pad_394[0x200];
    Sub594 *unk_594;
    s32 unk_598;
    s32 unk_59C;
    s32 unk_5A0;
    s16 unk_5A4;
    s16 unk_5A6;
} Player_2;
extern u16 D_80073DF8[];
extern u16 D_80073E10[];
extern u16 D_80073E24[];
extern u16 D_80073E48[];
extern u16 D_80073E58[];
extern u16 D_80073E68[];
void func_8004AD28(s32 x, s32 y, char *str, s32 color);
extern s32 D_801711D8;
extern s32 D_801C0150;
s32 func_8001A374(PlayerState *p);
s32 func_8001D920(s32 player);
typedef struct {
    u8 pad_00[0x24];
    u8 unk_24;
    u8 unk_25;
    u8 pad_26[0x02];
    s16 unk_28;
    s16 unk_2A;
    u8 pad_2C[0x04];
    u32 flags;
    u8 unk_34;
    u8 pad_35[0x87];
    s16 field[22][12];
} Player_3;
void func_80020C38(void);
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
extern s16 D_80124950[22][12];
extern POLY_FT4 D_8012AF70[2][2];
void func_8001A320(PlayerState *p);
void func_8001A3E0(PlayerState *p);
void func_8001A5A8(PlayerState *p);
void func_8001A664(PlayerState *p);
void func_8001A6E4(PlayerState *p, u8 col, u8 row, u32 lines);
void func_8001A834(PlayerState *p);
void func_8002EF7C(void);
void func_8002F078(void);
void func_8003EEA8(s16 arg0);
Channel *func_8004ED18(void);
void func_8005018C(u8 *, void *);
u16 func_80051DCC(s32 arg0);
Unk594 *func_80051E80(s32 arg0);
u8 func_80051EB4(PlayerState *p);
s32 func_80051F98(Unk594 *s, PlayerState *p);
void func_80053228(PlayerState *p);
void func_80055EEC(void *dst, s32 c, s32 n);
#define SOUND_CLEAR_800() do { D_801C005C &= ~0x800; } while (0)
typedef struct {
    u8 data[0x5DC8];
} PlayerBufA;
typedef struct {
    u8 data[0x11F88];
} PlayerBufB;
typedef struct {
    u8 data[0x98C];
} Panel;
typedef struct {
    u16 x;
    u16 y;
    u16 flags;
    s16 rot;
    s32 unk_8;
    s32 unk_C;
} Piece;
extern PlayerBufA D_800E8370[2];
extern PlayerBufB D_800F3F00[2];
extern SPRT_16 D_80124B70[2][2][400];
extern Panel D_80120FF0[2];
extern Panel D_80122310[2];
extern Panel D_80123630[2];
extern PlayerState D_80176EE0;
extern PlayerBufA D_800EE138;
extern PlayerBufB D_80105E88;
extern SPRT_16 D_80127D70[2][400];
extern Panel D_8012197C;
extern Panel D_80122C9C;
extern Panel D_80123FBC;
void func_80031010(s32);
void func_80031210(s32 x, s32 y, s32 z);
void func_80031250(s32 x, s32 y, s32 z);
void func_80031384(void *arg);
void func_8006038C(MATRIX *a, MATRIX *b, MATRIX *c);
#define SCRATCH_ROT ((SVECTOR *)0x1F800020)
typedef struct {
    POLY_FT4 prim[2];
    u8 pad_50[0x28];
} CellPrim;
typedef struct {
    POLY_F4 prim[2];
    u8 pad_30[0x2C];
} BarPrim;
typedef struct {
    s16 unk_00;
    s16 unk_02;
    CellPrim cells[200];
    u32 end;
} CellList;
typedef struct {
    s16 unk_00;
    s16 unk_02;
    BarPrim bars[800];
    u32 end;
} BarList;
typedef struct {
    u8 data[0x48EC];
} PlayerGfx;
extern PlayerGfx D_80117E10[];
extern DR_TPAGE D_8012B010[][2];
void func_800588D0(POLY_FT4 *p);
void func_800588BC(POLY_F4 *p);
void func_80058844(void *p, s32 tge);
u16 func_8005863C(s32 tp, s32 abr, s32 x, s32 y);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
typedef struct {
    u32 tag;
    u32 color;
    u32 xy0;
    u32 xy1;
} LinePrim;
typedef struct {
    POLY_FT4 prim[2];
    SVECTOR v[4];
    u8 pad_70[0x08];
} CellPrim_2;
typedef struct {
    POLY_F4 prim[2];
    u8 pad_30[0x04];
    SVECTOR v[4];
    u8 pad_54[0x08];
} BarPrim_2;
typedef struct {
    s16 count;
    s16 type;
} PrimHeader;
typedef struct {
    PrimHeader hdr;
    CellPrim_2 cells[1];
} CellModel;
typedef struct {
    PrimHeader hdr;
    BarPrim_2 bars[1];
} BarModel;
typedef struct {
    DR_TPAGE tpage[2];
} FieldTPage;
extern s32 *D_80176924;
extern s32 *D_80176928;
extern s32 *D_8017692C;
extern u8 D_801859B8[];
void func_80060C3C();
void func_80060CCC(PlayerState *);
s32 func_80060F9C(s32 a, s32 b, s32 c);
void func_80050BD0(void *, void *, s32);
typedef struct {
    POLY_G4 prim[2];
    u8 pad_48[0x04];
    SVECTOR v[4];
    u8 pad_6C[0x20];
} FacePrim;
s32 func_80049EE4(void);
s32 func_80049F24(PlayerState *p);
typedef struct {
    POLY_FT4 prim[2];
    u8 pad_50[0x28];
} PanelCell;
typedef struct {
    POLY_F4 prim[2];
    u8 pad_30[0x2C];
} PanelBar;
typedef struct {
    s16 cell_w;
    s16 cell_h;
    PanelCell cells[8];
    s16 bar_w;
    s16 bar_h;
    PanelBar bars[16];
    u32 end;
} Panel_2;
typedef struct {
    PrimHeader hdr;
    CellPrim_2 cells[8];
    PrimHeader bar_hdr;
    BarPrim_2 bars[32];
} PieceModel;
typedef struct {
    u16 x;
    u16 y;
    u16 flags;
    s16 rot;
} Piece_2;
extern u8 D_80079E88[][4][4][4];
s32 func_80055F1C(void);
typedef struct {
    s16 x;
    s16 y;
    u16 unk_4;
    u16 unk_6;
} Unk18DD8;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec;
typedef struct {
    u8 pad_00[0x3A];
    s16 repeat;
} RepeatState;
typedef struct {
    u8 active;
    u8 unk_01;
    u8 type;
    u8 arg;
    u8 pad_04[0x04];
    s16 y;
    s16 x;
    s16 kind;
    u8 pad_0E[0xAA];
    PlayerState *owner;
} BlockObj;
typedef struct {
    POLY_F4 poly[2];
    s32 unk30;
    SVECTOR v[4];
    u8 pad54[8];
} CubeFace;
typedef struct {
    s16 count;
    s16 unk02;
    CubeFace face[6];
    s32 end;
} CubeModel;
extern u8 D_8007A0C8[][3];
void func_800313D8(s16 angle, s32 arg1);
void func_80051854(void);
void func_8005186C(void);
s32 func_8005FA5C(s32 a);
s32 func_8005FB2C(s32 a);
typedef struct {
    u8 pad[0xBC];
    s16 board[22][12];
} BoardState;

void func_80011248(Player_3 *p);
void func_800113D8(PlayerState *p);
void func_80011478(PlayerState *obj);
void func_800114E0(PlayerState *p);
void func_80011550(PlayerState *p);
void func_80015BCC(PlayerState *p);
void func_80016084(PlayerState *p, CellModel *cellModel, BarModel *barModel, LinePrim *line);
void func_80017060(s32 arg0, PrimHeader *hdr);
void func_800174B8(PlayerState *p, PrimHeader *model);
void func_80017B74(Piece_2 *pc, PieceModel *model, PlayerState *p);
void func_800181F4(Piece_2 *pc, PieceModel *model, PlayerState *p);
void func_80018808(Piece_2 *pc, PieceModel *model, PlayerState *p);
void func_80018DD8(PlayerState *p, Unk18DD8 *out);
void func_80018E4C(PlayerState *obj, Vec *v);
void func_80018E98(PlayerState *p, RECT *r);
s32 func_80018F7C(PlayerState *p, s16 x, s16 y, s16 rot);
s32 func_8001910C(PlayerState *p, s16 x, s16 y, s16 rot);
void func_80019470(PlayerState *p);
s32 func_8001965C(RepeatState *s, s32 pad);
void func_80019740(PlayerState *p);
s32 func_8001A040(BoardState *arg0);

s16 D_80072024[][4][3] = {
    { { -80, 304, 5 }, { -70, 304, 5 }, { -80, 4, 5 }, { -70, 4, 5 } },
    { { 70, 304, 5 }, { 80, 304, 5 }, { 70, 4, 5 }, { 80, 4, 5 } },
    { { -70, 14, 5 }, { 70, 14, 5 }, { -70, 4, 5 }, { 70, 4, 5 } },
    { { -70, 304, 5 }, { 70, 304, 5 }, { -70, 294, 5 }, { 70, 294, 5 } },
    { { 80, 304, -5 }, { 70, 304, -5 }, { 80, 4, -5 }, { 70, 4, -5 } },
    { { -70, 304, -5 }, { -80, 304, -5 }, { -70, 4, -5 }, { -80, 4, -5 } },
    { { 70, 14, -5 }, { -70, 14, -5 }, { 70, 4, -5 }, { -70, 4, -5 } },
    { { 70, 304, -5 }, { -70, 304, -5 }, { 70, 294, -5 }, { -70, 294, -5 } },
    { { 80, 304, 5 }, { -80, 304, 5 }, { 80, 304, -5 }, { -80, 304, -5 } },
    { { 70, 14, 5 }, { -70, 14, 5 }, { 70, 14, -5 }, { -70, 14, -5 } },
    { { 70, 294, -5 }, { -70, 294, -5 }, { 70, 294, 5 }, { -70, 294, 5 } },
    { { 80, 4, -5 }, { -80, 4, -5 }, { 80, 4, 5 }, { -80, 4, 5 } },
    { { -80, 304, -5 }, { -80, 304, 5 }, { -80, 4, -5 }, { -80, 4, 5 } },
    { { 70, 294, -5 }, { 70, 294, 5 }, { 70, 14, -5 }, { 70, 14, 5 } },
    { { -70, 294, 5 }, { -70, 294, -5 }, { -70, 14, 5 }, { -70, 14, -5 } },
    { { 80, 304, 5 }, { 80, 304, -5 }, { 80, 4, 5 }, { 80, 4, -5 } },
};

u8 D_800721A4[19][2] = {
    { 0, 10 }, { 10, 10 }, { 20, 10 }, { 30, 10 }, { 40, 10 }, { 50, 10 }, { 60, 10 }, { 70, 10 },
    { 0, 20 }, { 10, 20 }, { 20, 20 }, { 30, 20 }, { 40, 20 }, { 50, 20 }, { 60, 20 }, { 70, 20 },
    { 0, 30 }, { 10, 30 }, { 10, 30 },
};

u8 D_800721CC[] = { 1, 1, 1, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 4, 1, 4, 1, 1 };

u8 D_800721E0[] = { 0x18, 0x15, 0x16, 0x13, 0x14, 0x12, 0x17, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0x74, 0x44, 0x72 };

void func_800100C4(void) {
    Player_4 *p;
    s32 i;
    s32 j;
    s32 n;

    D_80176930 = 0;
    for (n = 0; n < 2; n++) {
        p = &D_80176938[n];
        p->other = &D_80176938[1 - n];
        p->unk_34 = n;
        p->unk_24 = 0;
        func_8001026C((Player *)p);
        p->unk_78[0] = p->unk_78[1] = p->unk_78[2] = 0;
        p->unk_80[0] = p->unk_80[1] = p->unk_80[2] = 0;
        p->unk_88[0] = p->unk_88[1] = p->unk_88[2] = 0;
        p->unk_90[0] = p->unk_90[1] = p->unk_90[2] = 0;
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 12; j++) {
                if (i == 0 || i == 21 || j == 0 || j == 11) {
                    p->field[i][j] = 1;
                } else if ((i + j) & 1) {
                    p->field[i][j] = 0;
                } else {
                    p->field[i][j] = func_80055F1C() % 7 + 2;
                }
            }
        }
        D_80179764[n] = 60;
        p->flags = 0x10;
    }
}

void func_8001026C(Player *p) {
    s32 i;
    s32 j;

    D_80124B60[p->unk_34] = 0;
    p->grade = 0;
    p->score = 0;
    p->unk_60 = 0;
    p->unk_62 = 0;
    p->unk_76 = 0;
    p->unk_66 = 0;
    p->unk_68 = 0;
    p->unk_70 = func_8002A544(p->grade);
    p->unk_50 = 1;
    p->unk_5A4 = 100;
    p->unk_5A6 = 100;
    p->bag_mask = 0xFFFFF;
    p->unk_9A &= ~0x100;
    p->unk_6C = 0;
    p->unk_74 = 0;
    p->unk_4C = 0;
    p->unk_54 = 0;
    p->unk_58 = 0;
    p->unk_3E = 0;
    p->unk_A8 = 0;
    p->unk_AA = 0;
    p->unk_98 = 0;
    p->unk_AB = 0;
    p->unk_38 = 0;
    p->unk_9C &= ~0x100;
    p->unk_594->unk_13 = 0;
    p->seed = D_80179474;
    i = (u16)rng_step(&p->seed, 1) % 7;
    j = 1;
    if (i == 1 || i == 2 || i == 5) {
        do {
            i = (u16)rng_step(&p->seed, 1) % 7;
            if (i != 1 && i != 2 && i != 5) {
                j = 0;
            }
        } while (j);
    }
    p->unk_9A = i + 2;
    p->unk_44[3] = 1;
    p->unk_44[2] = 1;
    p->unk_44[1] = 1;
    p->unk_44[0] = 1;
    p->unk_48[3] = 2;
    p->unk_48[2] = 2;
    p->unk_48[1] = 2;
    p->unk_48[0] = 2;
    p->unk_44[0] = p->unk_9A - 2;
    p->unk_388 = 0;
    p->unk_38C = 0;
    p->unk_390 = 0;
    p->unk_35 = 0;
    D_8012B030[p->unk_34] = 0;
    p->unk_5A0 = 0;
    p->unk_59C = 0;
    p->unk_598 = 0;
    func_80048ECC(p->unk_34);
    p->unk_78[2] = 0;
    p->unk_78[1] = 0;
    p->unk_78[0] = 0;
    p->unk_80[2] = 0;
    p->unk_80[1] = 0;
    p->unk_80[0] = 0;
    p->unk_88[2] = 0;
    p->unk_88[1] = 0;
    p->unk_88[0] = 0;
    p->unk_90[2] = 0;
    p->unk_90[1] = 0;
    p->unk_90[0] = 0;
    for (i = 0; i < 22; i++) {
        for (j = 0; j < 12; j++) {
            if (i == 0 || j == 0 || j == 11) {
                p->field[i][j] = 1;
            } else {
                p->field[i][j] = 0;
            }
        }
    }
    for (i = 0; i < 12; i++) {
        p->field[0][i] = 0x60;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 10; j++) {
            p->unk_2CC[i][j] = 0;
        }
    }
    p->flags &= ~0x10;
    p->flags &= ~0x4;
    p->flags &= ~0x800;
    p->flags &= ~0x1000;
    p->flags &= ~0x100;
    p->flags &= ~0x200;
    p->flags &= ~0x4000;
    p->flags &= ~0x2000;
    p->flags &= ~0x8000;
    p->flags &= ~0x10000;
    p->flags &= ~0x20;
    p->flags |= 0x20000;
    p->flags &= ~0x40000;
    p->flags &= ~0x80000;
    p->flags |= 0x400000;
    p->flags &= ~0x2000000;
    p->flags &= ~0x4000000;
    D_801C005C &= ~0x40;
    D_801C005C &= ~0x80;
}

void func_80010630(Player_2 *p) {
    s32 i;
    s32 j;

    D_80124B60[p->unk_34] = 0;
    p->grade = 0;
    p->score = 0;
    p->unk_60 = 0;
    p->unk_62 = 0;
    p->unk_76 = 0;
    p->unk_38 = 0;
    p->unk_66 = 0;
    p->unk_70 = func_8002A544(p->grade);
    p->unk_50 = 1;
    p->unk_5A4 = 100;
    p->unk_5A6 = 100;
    p->unk_9A &= ~0x100;
    p->unk_6C = 0;
    p->unk_74 = 0;
    p->unk_4C = 0;
    p->unk_54 = 0;
    p->unk_58 = 0;
    p->unk_68 = 0;
    p->unk_3E = 0;
    p->unk_A8 = 0;
    p->unk_AA = 0;
    p->unk_AB = 0;
    p->unk_98 = 0;
    p->unk_9C &= ~0x100;
    p->unk_594->unk_13 = 0;
    p->unk_388 = 0;
    p->unk_38C = 0;
    p->unk_390 = 0;
    p->unk_35 = 0;
    p->unk_598 = p->unk_59C = p->unk_5A0 = 0;
    p->unk_78[0] = p->unk_78[1] = p->unk_78[2] = 0;
    p->unk_80[0] = p->unk_80[1] = p->unk_80[2] = 0;
    p->unk_88[0] = p->unk_88[1] = p->unk_88[2] = 0;
    p->unk_90[0] = p->unk_90[1] = p->unk_90[2] = 0;
    for (i = 0; i < 22; i++) {
        for (j = 0; j < 12; j++) {
            if (i == 0 || j == 0 || j == 11) {
                p->field[i][j] = 1;
            } else {
                p->field[i][j] = 0;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        for (j = 9; j >= 0; j--) {
            p->unk_2CC[i][j] = 0;
        }
    }
}

void func_800107CC(PlayerState *p) {
    switch (p->unk_24) {
    case 0:
        func_80011248(p);
        break;
    case 1:
        func_800113D8(p);
        break;
    case 2:
        func_80011478(p);
        break;
    case 3:
        func_800114E0(p);
        break;
    case 4:
        func_80011550(p);
        break;
    }
}

void func_8001085C(PlayerState *p) {
    s32 id;
    s32 c;
    s32 x;

    id = p->unk_34;
    switch ((D_801859F0 >> 8) & 3) {
    case 0:
    case 2:
        c = 0;
        break;
    case 1:
        c = id;
        break;
    }
    if ((D_801859F0 & 0x1F) == 0x11 || D_80172378.credits[c] != 0) {
        x = D_801C2120[id] & 0xF0FA;
        if (x != 0) {
            if (x == D_80073DF8[D_80172328[0][id]]) {
                D_80172328[0][id]++;
            } else {
                D_80172328[0][id] = 0;
            }
        }
        if (D_80073DF8[D_80172328[0][id]] == 0xFFFF) {
            D_801C005C |= 0x10000;
        }
        x = D_801C2120[id] & 0xF0FA;
        if (x != 0) {
            if (x == D_80073E10[D_80172328[1][id]]) {
                D_80172328[1][id]++;
            } else {
                D_80172328[1][id] = 0;
            }
        }
        if (D_80073E10[D_80172328[1][id]] == 0xFFFF) {
            D_801C005C |= 0x40000;
        }
        if (D_801C0068.region != 2) {
            x = D_801C2120[id] & 0xF0FA;
            if (x != 0) {
                if (x == D_80073E24[D_80172328[2][id]]) {
                    D_80172328[2][id]++;
                } else {
                    D_80172328[2][id] = 0;
                }
            }
            if (D_80073E24[D_80172328[2][id]] == 0xFFFF) {
                D_801C005C |= 0x80000;
            }
        }
        x = D_801C2120[id] & 0xF0FA;
        if (x != 0) {
            if (x == D_80073E48[D_80172328[3][id]]) {
                D_80172328[3][id]++;
            } else {
                D_80172328[3][id] = 0;
            }
        }
        if (D_80073E48[D_80172328[3][id]] == 0xFFFF) {
            D_801C005C |= 0x100000;
        }
        x = D_801C2120[id] & 0xF0FA;
        if (x != 0) {
            if (x == D_80073E58[D_80172328[4][id]]) {
                D_80172328[4][id]++;
            } else {
                D_80172328[4][id] = 0;
            }
        }
        if (D_80073E58[D_80172328[4][id]] == 0xFFFF) {
            D_801C005C |= 0x200000;
        }
        x = D_801C2120[id] & 0xF0FA;
        if (x != 0) {
            if (x == D_80073E68[D_80172328[5][id]]) {
                D_80172328[5][id]++;
            } else {
                D_80172328[5][id] = 0;
            }
        }
        if (D_80073E68[D_80172328[5][id]] == 0xFFFF) {
            D_801C005C |= 0x800000;
        }
    }
    x = 0x14;
    if (id != 0) {
        x = 0xE0;
    }
    if (D_801C1208 & 0x10000) {
        func_8004AD28(x, 0x88, "20G  MODE", 2);
    }
    if (D_801C1208 & 0x40000) {
        func_8004AD28(x, 0x90, "BIG  MODE", 2);
    }
    if (D_801C1208 & 0x80000) {
        func_8004AD28(x, 0x98, "UKI  MODE", 2);
    }
    if (D_801C1208 & 0x100000) {
        func_8004AD28(x, 0xA0, "REV  MODE", 2);
    }
    if (D_801C1208 & 0x200000) {
        func_8004AD28(x, 0xA8, "MONO MODE", 2);
    }
    if (D_801C1208 & 0x800000) {
        func_8004AD28(x, 0xB0, "TLS  MODE", 2);
    }
}

void func_80010DBC(PlayerState *p) {
    PlayerState *o;
    s32 mask;

    o = p->other;
    if (func_8001D920(p->unk_34) == 0) {
        return;
    }
    p->unk_24 = 2;
    func_80010630(p);
    if (p->unk_34 == 0) {
        D_801C005C |= 0x200;
    } else {
        D_801C005C |= 0x400;
    }
    D_801C1208 = D_801C005C;
    mask = 0x200;
    if (p->unk_34 == 0) {
        mask = 0x400;
    }
    if (!(D_801C1208 & 0x100)) {
        if (D_801C1208 & 0x800) {
            if (D_801C1208 & mask) {
                D_801C0068.unk_06 = 1;
                D_80179474 = (u16)(D_80179474 + 1) + func_80055F1C();
                o->flags |= 0x10;
                p->flags |= 4;
                o->flags |= 4;
                p->flags &= ~8;
                D_801C005C |= 0x14;
                D_801C1208 = D_801C005C;
                o->flags &= ~8;
                if (o->flags & 0x800000) {
                    p->flags |= 0x800000;
                } else {
                    p->flags &= ~0x800000;
                }
                if (o->flags & 0x1000000) {
                    p->flags |= 0x1000000;
                } else {
                    p->flags &= ~0x1000000;
                }
                if (o->flags & 0x8000000) {
                    p->flags |= 0x8000000;
                } else {
                    p->flags &= ~0x8000000;
                }
                if (o->flags & 0x10000000) {
                    p->flags |= 0x10000000;
                } else {
                    p->flags &= ~0x10000000;
                }
                if (o->flags & 0x20000000) {
                    p->flags |= 0x20000000;
                } else {
                    p->flags &= ~0x20000000;
                }
                if (o->flags & 0x40000000) {
                    p->flags |= 0x40000000;
                } else {
                    p->flags &= ~0x40000000;
                }
                if (func_8001A374(p) != 0) {
                    D_801C0150++;
                }
                return;
            }
            D_80172300.unk_10 = 0;
        }
    } else {
        if (D_801C1208 & 0x10000) {
            D_801C005C &= ~0x10000;
            p->flags |= 0x800000;
        } else {
            p->flags &= ~0x800000;
        }
        if (D_801C1208 & 0x40000) {
            D_801C005C &= ~0x40000;
            p->flags |= 0x1000000;
        } else {
            p->flags &= ~0x1000000;
        }
        if (D_801C1208 & 0x80000) {
            D_801C005C &= ~0x80000;
            p->flags |= 0x8000000;
        } else {
            p->flags &= ~0x8000000;
        }
        if (D_801C1208 & 0x100000) {
            D_801C005C &= ~0x100000;
            p->flags |= 0x10000000;
        } else {
            p->flags &= ~0x10000000;
        }
        if (D_801C1208 & 0x200000) {
            D_801C005C &= ~0x200000;
            p->flags |= 0x20000000;
        } else {
            p->flags &= ~0x20000000;
        }
        if (D_801C1208 & 0x800000) {
            D_801C005C &= ~0x800000;
            p->flags |= 0x40000000;
        } else {
            p->flags &= ~0x40000000;
        }
    }
    if (func_8001A374(p) != 0) {
        D_801711D8++;
    }
}

void func_80011248(Player_3 *p) {
    s32 i;
    s32 id;
    s32 r;

    id = p->unk_34;
    switch (p->unk_25) {
    case 0:
        p->unk_25 = 1;
        p->unk_28 = 1;
        p->unk_2A = 4;
        for (i = 0; i < 6; i++) {
            D_80172328[i][id] = 0;
        }
    case 1:
        r = p->unk_28;
        p->unk_25++;
        for (i = 0; i < 11; i++) {
            if (p->field[r][i] != 0) {
                p->field[r][i] = 1;
            }
        }
        p->unk_2A = 4;
        break;
    case 2:
        if (--p->unk_2A == 0) {
            if (++p->unk_28 >= 22) {
                p->unk_25 = 0;
                p->unk_24++;
            } else {
                p->unk_25 = 1;
            }
        }
        break;
    }
    if (p->flags & 8) {
        return;
    }
    if (D_801C1208 & 0x100) {
        func_8001085C(p);
    } else if (!(D_801C1208 & 0x800)) {
        return;
    }
    func_80010DBC(p);
}

void func_800113D8(PlayerState *p) {
    if (p->flags & 8) {
        return;
    }
    p->unk_78[1] += 12;
    p->unk_78[1] %= 0x1000;
    if (D_801C1208 & 0x100) {
        func_8001085C(p);
    } else if (!(D_801C1208 & 0x800)) {
        return;
    }
    func_80010DBC(p);
}

void func_80011478(PlayerState *obj) {
    obj->unk_24 = 3;
    obj->flags = (obj->flags | 0x90) & ~1;
    D_801C005C |= 0x80;
    func_80010630(obj);
    obj->unk_9C |= 0x400;
}

void func_800114E0(PlayerState *p) {
    u32 flags;

    if (!(D_801C1208 & 3)) {
        p->unk_24 = 4;
        p->unk_25 = 0;
        func_80020C38();
        p->flags |= 1;
        func_8001026C(p);
        flags = p->flags;
        flags &= ~4;
        flags &= ~0x80;
        p->flags = flags;
    }
}

void func_80011550(PlayerState *p) {
    IntroWork *w = (IntroWork *)0x801E4000;
    PlayerState *other;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 count;
    s32 piece;
    s32 speed;
    s32 y;
    s32 rot;
    u16 pad;
    u16 move;
    s32 key;
    long lines;
    u8 cleared;
    s32 col;
    s32 bonus;
    s32 row;
    s32 first;
    Object *obj;
    Object *o2;
    Object *o3;
    Object *o4;
    Channel *ch;
    u8 rank;

    if (p->unk_62 >= 100 && !(p->flags & 0x40000000)) {
        p->flags &= ~0x400000;
    } else {
        p->flags |= 0x400000;
    }
    if (p->flags & 0x100000) {
        func_80053228(p);
        if (!(D_801C1208 & 0x100)) {
            SOUND_CLEAR_800();
        }
        func_8003EEA8(p->unk_34 + 6);
    }
    if (p->flags & 0x200000) {
        p->flags &= ~0x200000;
        p->unk_25 = 0x6E;
        p->flags = (p->flags & ~1) | 0x20000;
        if (!(D_801C1208 & 0x100)) {
            SOUND_CLEAR_800();
        }
    }
    other = p->other;
    switch (p->unk_25) {
    case 0:
        if ((D_801C1208 & 8) || D_801C0068.unk_03 != 0) {
            p->unk_25 = 10;
            p->flags &= ~0x20000;
        } else {
            p->unk_25 = 0x5A;
            p->unk_28 = 0;
        }
        D_801C005C &= ~0x20;
        break;
    case 0x5A:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        func_800588D0(&w->poly[p->unk_34][D_80179770]);
        func_8005881C(&w->poly[p->unk_34][D_80179770], 1);
        setUV4(&w->poly[p->unk_34][D_80179770], 0, 0xD3, 0x64, 0xD3, 0, 0xE6, 0x64, 0xE6);
        w->poly[p->unk_34][D_80179770].tpage = func_80051DCC(2);
        w->poly[p->unk_34][D_80179770].clut = 0x7A48;
        setRGB0(&w->poly[p->unk_34][D_80179770], p->unk_28 * 5, p->unk_28 * 5, p->unk_28 * 5);
        if (D_801C1208 & 0x100) {
            if (p->unk_34 != 0) {
                setXY4(&w->poly[p->unk_34][D_80179770], 0xD3, 0x6E, 0x137, 0x6E, 0xD3, 0x81, 0x137, 0x81);
            } else {
                setXY4(&w->poly[p->unk_34][D_80179770], 6, 0x6E, 0x6A, 0x6E, 6, 0x81, 0x6A, 0x81);
            }
        } else {
            setXY4(&w->poly[p->unk_34][D_80179770], 0x6E, 0x6E, 0xD2, 0x6E, 0x6E, 0x81, 0xD2, 0x81);
        }
        func_8005018C(D_80179768 + 0x78, &w->poly[p->unk_34][D_80179770]);
        if (!(D_801C1208 & 3)) {
            p->unk_28++;
        }
        if (p->unk_28 >= 0x1A) {
            p->unk_28 = 0;
            p->unk_25++;
            func_8003F028(0, 0x20, -1);
            w->poly[p->unk_34][D_80179770 ^ 1].y0 = w->poly[p->unk_34][D_80179770].y0;
            w->poly[p->unk_34][D_80179770 ^ 1].y1 = w->poly[p->unk_34][D_80179770].y1;
            w->poly[p->unk_34][D_80179770 ^ 1].y2 = w->poly[p->unk_34][D_80179770].y2;
            w->poly[p->unk_34][D_80179770 ^ 1].y3 = w->poly[p->unk_34][D_80179770].y3;
            w->poly[p->unk_34][D_80179770 ^ 1].r0 = w->poly[p->unk_34][D_80179770].r0;
            w->poly[p->unk_34][D_80179770 ^ 1].g0 = w->poly[p->unk_34][D_80179770].g0;
            w->poly[p->unk_34][D_80179770 ^ 1].b0 = w->poly[p->unk_34][D_80179770].b0;
        }
        break;
    case 0x5B:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        func_8005881C(&w->poly[p->unk_34][D_80179770], 0);
        setRGB0(&w->poly[p->unk_34][D_80179770], 0x80, 0x80, 0x80);
        if (!(D_801C1208 & 3)) {
            p->unk_28++;
        }
        func_800588D0(&w->poly2[p->unk_34][D_80179770]);
        func_8005881C(&w->poly2[p->unk_34][D_80179770], 0);
        setUV4(&w->poly2[p->unk_34][D_80179770], 0, 0xD3, 0x64, 0xD3, 0, 0xE6, 0x64, 0xE6);
        setRGB0(&w->poly2[p->unk_34][D_80179770], 0x80, 0x80, 0x80);
        if (D_801C1208 & 0x100) {
            if (p->unk_34 != 0) {
                setXY4(&w->poly2[p->unk_34][D_80179770], 0xD3, 0x6E, 0x137, 0x6E, 0xD3, 0x81, 0x137, 0x81);
            } else {
                setXY4(&w->poly2[p->unk_34][D_80179770], 6, 0x6E, 0x6A, 0x6E, 6, 0x81, 0x6A, 0x81);
            }
        } else {
            setXY4(&w->poly2[p->unk_34][D_80179770], 0x6E, 0x6E, 0xD2, 0x6E, 0x6E, 0x81, 0xD2, 0x81);
        }
        w->poly2[p->unk_34][D_80179770].tpage = func_80051DCC(2);
        w->poly2[p->unk_34][D_80179770].clut = 0x7A48;
        func_8005018C(D_80179768 + 0x78, &w->poly2[p->unk_34][D_80179770]);
        if (p->unk_28 >= 0x1F) {
            p->unk_28 = 0;
            p->unk_25++;
        }
        break;
    case 0x5C:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        func_8005881C(&w->poly[p->unk_34][D_80179770], 1);
        setRGB0(&w->poly[p->unk_34][D_80179770], 0x96 - p->unk_28 * 6, 0x7D - p->unk_28 * 5, 0x7D - p->unk_28 * 5);
        if (D_801C1208 & 0x100) {
            if (p->unk_34 != 0) {
                setXY4(&w->poly[p->unk_34][D_80179770], 0xD3, 0x6E, 0x137, 0x6E, 0xD3, 0x81, 0x137, 0x81);
            } else {
                setXY4(&w->poly[p->unk_34][D_80179770], 6, 0x6E, 0x6A, 0x6E, 6, 0x81, 0x6A, 0x81);
            }
        } else {
            setXY4(&w->poly[p->unk_34][D_80179770], 0x6E, 0x6E, 0xD2, 0x6E, 0x6E, 0x81, 0xD2, 0x81);
        }
        func_8005018C(D_80179768 + 0x78, &w->poly[p->unk_34][D_80179770]);
        if (!(D_801C1208 & 3)) {
            p->unk_28++;
        }
        if (p->unk_28 >= 0x1A) {
            p->unk_28 = 0;
            p->unk_25++;
        }
        break;
    case 0x5D:
        p->unk_25++;
        break;
    case 0x5E:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        func_800588D0(&w->poly[p->unk_34][D_80179770]);
        func_8005881C(&w->poly[p->unk_34][D_80179770], 1);
        setUV4(&w->poly[p->unk_34][D_80179770], 0x70, 0xD3, 0x9E, 0xD3, 0x70, 0xE3, 0x9E, 0xE3);
        w->poly[p->unk_34][D_80179770].tpage = func_80051DCC(2);
        w->poly[p->unk_34][D_80179770].clut = 0x7A48;
        setRGB0(&w->poly[p->unk_34][D_80179770], p->unk_28 * 5, p->unk_28 * 5, p->unk_28 * 5);
        if (D_801C1208 & 0x100) {
            if (p->unk_34 != 0) {
                setXY4(&w->poly[p->unk_34][D_80179770], 0xEE, 0x70, 0x11C, 0x70, 0xEE, 0x80, 0x11C, 0x80);
            } else {
                setXY4(&w->poly[p->unk_34][D_80179770], 0x21, 0x70, 0x4F, 0x70, 0x21, 0x80, 0x4F, 0x80);
            }
        } else {
            setXY4(&w->poly[p->unk_34][D_80179770], 0x89, 0x70, 0xB7, 0x70, 0x89, 0x80, 0xB7, 0x80);
        }
        func_8005018C(D_80179768 + 0x78, &w->poly[p->unk_34][D_80179770]);
        if (!(D_801C1208 & 3)) {
            p->unk_28++;
        }
        if (p->unk_28 >= 0x1A) {
            p->unk_28 = 0;
            p->unk_25++;
            func_8003F028(0, 0x21, -1);
            w->poly[p->unk_34][D_80179770 ^ 1].y0 = w->poly[p->unk_34][D_80179770].y0;
            w->poly[p->unk_34][D_80179770 ^ 1].y1 = w->poly[p->unk_34][D_80179770].y1;
            w->poly[p->unk_34][D_80179770 ^ 1].y2 = w->poly[p->unk_34][D_80179770].y2;
            w->poly[p->unk_34][D_80179770 ^ 1].y3 = w->poly[p->unk_34][D_80179770].y3;
            w->poly[p->unk_34][D_80179770 ^ 1].r0 = w->poly[p->unk_34][D_80179770].r0;
            w->poly[p->unk_34][D_80179770 ^ 1].g0 = w->poly[p->unk_34][D_80179770].g0;
            w->poly[p->unk_34][D_80179770 ^ 1].b0 = w->poly[p->unk_34][D_80179770].b0;
        }
        break;
    case 0x5F:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        func_8005881C(&w->poly[p->unk_34][D_80179770], 0);
        setRGB0(&w->poly[p->unk_34][D_80179770], 0x80, 0x80, 0x80);
        if (!(D_801C1208 & 3)) {
            p->unk_28++;
        }
        func_8005018C(D_80179768 + 0x78, &w->poly[p->unk_34][D_80179770]);
        if (p->unk_28 >= 0x1F) {
            p->unk_28 = 0;
            p->unk_25++;
        }
        break;
    case 0x60:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        func_8005881C(&w->poly[p->unk_34][D_80179770], 1);
        setRGB0(&w->poly[p->unk_34][D_80179770], 0x7D - p->unk_28 * 5, 0x7D - p->unk_28 * 5, 0x7D - p->unk_28 * 5);
        if (D_801C1208 & 0x100) {
            if (p->unk_34 != 0) {
                setXY4(&w->poly[p->unk_34][D_80179770], 0xEE, 0x70, 0x11C, 0x70, 0xEE, 0x80, 0x11C, 0x80);
            } else {
                setXY4(&w->poly[p->unk_34][D_80179770], 0x21, 0x70, 0x4F, 0x70, 0x21, 0x80, 0x4F, 0x80);
            }
        } else {
            setXY4(&w->poly[p->unk_34][D_80179770], 0x89, 0x70, 0xB7, 0x70, 0x89, 0x80, 0xB7, 0x80);
        }
        func_8005018C(D_80179768 + 0x78, &w->poly[p->unk_34][D_80179770]);
        if (!(D_801C1208 & 3)) {
            p->unk_28++;
        }
        if (p->unk_28 >= 0x1A) {
            p->unk_25 = 10;
            p->flags &= ~0x20000;
        }
        break;
    case 0x64:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (!(D_801C1208 & 3) && !(p->flags & 8)) {
            if (p->flags & 0x4000000) {
                if (!(p->flags & 0x2000000)) {
                    p->flags &= ~0x4000000;
                    p->unk_25 = 10;
                }
            } else {
                p->unk_25 = 10;
            }
        }
        break;
    case 10:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (D_801C1208 & 3) {
            break;
        }
        if (p->flags & 8) {
            break;
        }
        p->flags &= ~0x2000;
        if (p->unk_AA != 0) {
            p->unk_25 = 0x46;
            if (p->flags & 0x8000000) {
                func_8003F028(0, 0x28, -1);
            }
            p->flags |= 0x20;
            break;
        }
        n = 3;
        p->unk_76++;
        p->unk_9C = p->unk_9A;
        do {
            piece = (u16)rng_step(&p->seed, 1) % 7;
            for (k = 0, count = 0; k < 4; k++) {
                if (p->history[k] == piece) {
                    count++;
                }
            }
            n--;
            if (count > 0) {
                piece = (u16)rng_step(&p->seed, 1) % 7;
            } else {
                n = 0;
            }
        } while (n != 0);
        for (k = 7; k > 0; k--) {
            p->history[k] = p->history[k - 1];
        }
        p->unk_9A = piece + 2;
        p->history[0] = piece;
        if ((p->flags & 0x1000000) || (D_801C1208 & 0x400000)) {
            p->unk_9C = (p->unk_9C & 0xFF0F) | 0x50;
        }
        if (D_801C1208 & 0x4000) {
            p->unk_9A = ((u8 *)0x80200000)[p->unk_76];
        }
        p->x.l = 0x40000;
        p->y.l = 0x15FFFF;
        p->unk_9E = 0;
        if (D_801C2128[p->unk_34] & 0x98) {
            if (D_801C2128[p->unk_34] & 0x88) {
                p->flags &= ~0x400;
                rot = (p->unk_9E + 1) % 4;
            } else {
                p->flags |= 0x400;
                rot = (p->unk_9E + 3) % 4;
            }
            if (func_80018F7C(p, p->x.w.hi, p->y.w.hi, rot) == 0) {
                func_8003F028(0, 4, -1);
                if (p->flags & 0x400) {
                    p->unk_9E = (p->unk_9E + 3) % 4;
                } else {
                    p->unk_9E = (p->unk_9E + 1) % 4;
                }
            }
        }
        p->flags &= ~0x200;
        j = D_80072C84[p->unk_62];
        if (p->flags & 0x800000) {
            j = 0x140000;
        }
        i = j >> 16;
        if (i > 0) {
            y = p->y.l - (j & 0xFFFF);
            if (func_80018F7C(p, p->x.w.hi, y >> 16, p->unk_9E) == 0) {
                do {
                    if (func_80018F7C(p, p->x.w.hi, (y >> 16) - 1, p->unk_9E) != 0) {
                        i = 0;
                    } else {
                        y -= 0x10000;
                    }
                    i--;
                } while (i > 0);
            }
            p->y.l = y;
        }
        if ((D_801C1208 & 0x2008) == 8) {
            if ((u16)p->unk_38 >= 0x13) {
                func_8001A834(p);
            } else if (p->unk_AB == 0) {
                p->unk_38++;
            }
        }
        p->unk_3C = 0x1E;
        if (func_80018F7C(p, p->x.w.hi, p->y.w.hi, p->unk_9E) != 0) {
            p->unk_25 = 0x6E;
            p->flags &= ~1;
            break;
        }
        if (p->unk_9C & 0x100) {
            func_8003F028(0, 0x1F, -1);
        } else {
            func_8003F028(0, D_800721E0[(p->unk_9A & 0xF) - 2], -1);
        }
        D_8012B030[p->unk_34] = 0;
        p->unk_25 = 0x14;
        break;
    case 0x14:
        pad = p->unk_34;
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (D_801C1208 & 3) {
            break;
        }
        if (p->flags & 0x2000) {
            p->flags &= ~0x2000;
            func_80019740(p);
            p->unk_25 = 0x64;
            break;
        }
        if (!(p->flags & 8)) {
            if (D_801859A0 & 2) {
                if (D_801C2120[p->unk_34] & 0x40) {
                    D_80176930++;
                    if (D_80176930 >= 0x12) {
                        D_80176930 = 0;
                    }
                    p->unk_9A = (p->unk_9A | 0x100) & 0x7FF;
                    p->unk_9A |= (D_80176930 + 1) << 11;
                }
                if (D_801C2128[p->unk_34] & 0x20) {
                    p->flags |= 0x2000;
                    break;
                }
            }
            move = func_8001965C(p, pad);
            if (p->unk_3C != 0) {
                if ((D_801C2120[pad] & 0x80) || (D_801C2120[pad] & 8) || (p->flags & 0x100)) {
                    if (func_8001910C(p, p->x.w.hi, p->y.w.hi, (p->unk_9E + 1) % 4) == 0) {
                        if ((p->unk_9C & 0xF0) == 0x40) {
                            i = p->unk_9C;
                            p->unk_9C &= 0xFFF0;
                            p->unk_9C |= p->unk_AC;
                            if (func_8001910C(p, p->x.w.hi, p->y.w.hi, p->unk_9E) != 0) {
                                p->unk_9C = i;
                            }
                            if (func_8001910C(p, p->x.w.hi, p->y.w.hi, (p->unk_9E + 1) % 4) == 0) {
                                p->unk_9E = (p->unk_9E + 1) % 4;
                            }
                        } else {
                            p->unk_9E = (p->unk_9E + 1) % 4;
                        }
                    }
                }
                p->flags &= ~0x100;
                if (D_801C2120[pad] & 0x10) {
                    if (func_8001910C(p, p->x.w.hi, p->y.w.hi, (p->unk_9E + 3) % 4) == 0) {
                        if ((p->unk_9C & 0xF0) == 0x40) {
                            i = p->unk_9C;
                            p->unk_9C &= 0xFFF0;
                            p->unk_9C |= p->unk_AC;
                            if (func_8001910C(p, p->x.w.hi, p->y.w.hi, p->unk_9E) != 0) {
                                p->unk_9C = i;
                            }
                            if (func_8001910C(p, p->x.w.hi, p->y.w.hi, (p->unk_9E + 3) % 4) == 0) {
                                p->unk_9E = (p->unk_9E + 3) % 4;
                            }
                        } else {
                            p->unk_9E = (p->unk_9E + 3) % 4;
                        }
                    }
                }
                key = 0x2000;
                if (p->flags & 0x10000000) {
                    key = 0x8000;
                }
                if (move == key && func_80018F7C(p, p->x.w.hi + 1, p->y.w.hi, p->unk_9E) == 0) {
                    p->x.w.hi++;
                }
                key = 0x8000;
                if (p->flags & 0x10000000) {
                    key = 0x2000;
                }
                if (move == key && func_80018F7C(p, p->x.w.hi - 1, p->y.w.hi, p->unk_9E) == 0) {
                    p->x.w.hi--;
                }
            }
            j = D_80072C84[p->unk_62];
            if ((D_801859A0 & 2) && (D_801C2128[0] & 0x40)) {
                j = 0x400;
            }
            key = 0x4000;
            if (p->flags & 0x10000000) {
                key = 0x1000;
            }
            if ((D_801C2128[pad] & 0xF000) == key) {
                D_8012B030[p->unk_34]++;
                if (j < 0x10000) {
                    j = 0x10000;
                }
            }
            if (p->flags & 0x800000) {
                j = 0x140000;
            }
            i = j >> 16;
            if (i <= 0) {
                y = p->y.l - j;
            } else {
                y = p->y.l - (j & 0xFFFF);
                if (func_80018F7C(p, p->x.w.hi, y >> 16, p->unk_9E) == 0) {
                    do {
                        if (func_80018F7C(p, p->x.w.hi, (y >> 16) - 1, p->unk_9E) != 0) {
                            i = 0;
                        } else {
                            y -= 0x10000;
                        }
                        i--;
                    } while (i > 0);
                }
            }
            speed = y >> 16;
            if (func_80018F7C(p, p->x.w.hi, speed, p->unk_9E) == 0) {
                if (speed < p->y.w.hi) {
                    p->unk_3C = 0x1E;
                }
                p->y.l = y;
            }
            if (func_80018F7C(p, p->x.w.hi, p->y.w.hi - 1, p->unk_9E) != 0) {
                if (p->unk_3C == 0x1E) {
                    func_8003F028(0, 1, -1);
                }
                p->y.w.lo = 0xFFFF;
                p->unk_3C--;
                i = 0x4000;
                if (p->flags & 0x10000000) {
                    i = 0x1000;
                }
                if ((D_801C2128[pad] & 0xF000) == i) {
                    p->unk_3C = 0;
                }
            }
            if (p->unk_9C & 0x400) {
                p->unk_3C = 0;
            }
        }
        if (p->unk_3C <= 0) {
            if (p->unk_6C == 0) {
                p->unk_6C = 1;
            }
            p->unk_25 = 0x1E;
        }
        break;
    case 0x1E:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (p->unk_6C > 0) {
            break;
        }
        if (p->unk_6C == -1) {
            p->unk_6C = 0;
        }
        if (D_801C1208 & 8) {
            for (i = 1; i < 21; i++) {
                for (j = 1; j < 11; j++) {
                    D_80124950[i][j] = p->field[i][j];
                }
            }
        }
        func_80019470(p);
        if (D_801859A0 & 2) {
            if (D_801C2128[p->unk_34] & 2) {
                for (i = 1; i < 21; i++) {
                    for (j = 1; j < 11; j++) {
                        p->field[i][j] = 0;
                    }
                }
            }
        }
        lines = 0;
        cleared = 0;
        p->unk_98 = 0;
        p->flags &= ~0x40;
        for (i = 1; i < 21; i++) {
            for (j = 1, n = 0; j < 11; j++) {
                if (p->field[i][j] == 0) {
                    n = 1;
                }
            }
            if (n == 0) {
                lines |= 1 << i;
                for (j = 1; j < 11; j++) {
                    if (other->unk_AA + cleared < 8 && (D_801C1208 & 8)) {
                        other->unk_2CC[other->unk_AA + cleared][j - 1] = D_80124950[i][j];
                    }
                    if (p->field[i][j] & 0x100) {
                        p->unk_98 = (u16)p->field[i][j] >> 11;
                        col = j;
                        bonus = i;
                    }
                }
                cleared++;
                p->flags |= 0x40;
            }
        }
        if (!(p->flags & 0x100000)) {
            if (cleared >= 4) {
                p->unk_50 += (cleared - 1) * 2;
                p->unk_62 += 4;
                p->unk_5A0++;
            } else if (cleared >= 3) {
                p->unk_50 += (cleared - 1) * 2;
                p->unk_62 += 3;
                p->unk_59C++;
                if (p->flags & 0x8000000) {
                    func_8003F028(0, 0x24, -1);
                }
            } else if (cleared >= 2) {
                p->unk_50 += (cleared - 1) * 2;
                p->unk_62 += 2;
                p->unk_598++;
                if (p->flags & 0x8000000) {
                    func_8003F028(0, 0x23, -1);
                }
            } else if (cleared == 1) {
                p->unk_62 += 1;
            } else {
                p->unk_50 = 1;
            }
            i = p->unk_62 >> 2;
            if (p->unk_62 & 3) {
                i++;
            }
            row = (i + D_8012B030[p->unk_34]) * cleared * p->unk_50;
        }
        p->unk_74 = (i + D_8012B030[p->unk_34]) * cleared;
        if (p->flags & 0x40000) {
            if (cleared == 0) {
                p->flags &= ~0x40000;
            } else {
                if (cleared >= 4) {
                    if (p->flags & 0x8000000) {
                        func_8003F028(0, 0x26, -1);
                    } else {
                        func_8003F028(0, 0xC, -1);
                    }
                } else {
                    func_8003F028(0, 9, -1);
                }
            }
        } else if (cleared >= 4) {
            if (p->flags & 0x8000000) {
                func_8003F028(0, 0x25, -1);
            } else {
                func_8003F028(0, 0xB, -1);
            }
            p->flags |= 0x40000;
        }
        if (other->unk_AA + cleared >= 9) {
            cleared = 8 - other->unk_AA;
        }
        if (p->unk_98 != 0) {
            func_8001A6E4(p, col, bonus, lines);
        }
        first = -1;
        for (i = 1; i < 21; i++) {
            n = 0;
            if (lines & (1 << i)) {
                for (j = 1; j < 11; j++) {
                    if ((p->field[i][j] & 0xF0) == 0x30) {
                        lines |= 0x80000000;
                        lines &= ~(1 << i);
                    }
                    if ((p->field[i][j] & 0xF0) == 0x20) {
                        lines |= 0x80000000;
                        lines &= ~(1 << i);
                        p->field[i][j] &= 0xFF0F;
                        n = 1;
                    } else {
                        obj = func_8004FDF4();
                        if (obj != NULL) {
                            obj->active = 1;
                            obj->type = 0;
                            obj->arg = 0;
                            obj->unk_08 = i;
                            obj->unk_0A = j;
                            if (first == -1) {
                                first = i;
                            }
                            if (p->flags & 0x20000000) {
                                obj->unk_0C = 1;
                            } else {
                                obj->unk_0C = p->field[i][j];
                            }
                            obj->owner = p;
                        }
                        p->field[i][j] = 0;
                    }
                }
                if (n != 0) {
                    cleared--;
                }
            }
        }
        if ((!(D_801859A0 & 2) || !(D_801C2128[p->unk_34] & 2)) && !(p->flags & 0x100000)) {
            if (D_801C0068.unk_03 == 0) {
                if (func_8001A040(p) != 0) {
                    if (D_801C1208 & 8) {
                        if (cleared >= 2) {
                            for (i = 0; i < cleared; i++) {
                                for (j = 1; j < 11; j++) {
                                    D_80124950[i][j] = other->unk_2CC[other->unk_AA + i][j - 1];
                                }
                            }
                            for (i = 0; i < cleared; i++) {
                                for (j = 1; j < 11; j++) {
                                    if (other->unk_AA + i < 8) {
                                        other->unk_2CC[other->unk_AA + i][j - 1] = D_80124950[i][j];
                                    }
                                }
                            }
                            for (i = 0; i < cleared; i++) {
                                for (j = 1; j < 11; j++) {
                                    if (other->unk_AA + i + cleared < 8) {
                                        other->unk_2CC[other->unk_AA + i + cleared][j - 1] = D_80124950[i][j];
                                    }
                                }
                            }
                            cleared *= 2;
                            if (other->unk_AA + cleared >= 9) {
                                cleared = 8 - other->unk_AA;
                            }
                        }
                        o2 = func_8004FDF4();
                        if (o2 != NULL) {
                            o2->active = 1;
                            o2->type = 8;
                            o2->arg = 0;
                            o2->owner = p;
                        }
                    } else {
                        p->unk_35++;
                        p->score += row * 4;
                        o3 = func_8004FDF4();
                        if (o3 != NULL) {
                            o3->active = 1;
                            o3->type = 8;
                            o3->arg = 1;
                            o3->owner = p;
                        }
                    }
                } else {
                    p->score += row;
                }
            } else if (D_801C0068.unk_13 != 1 && D_801C0068.unk_13 != 3) {
                if (func_8001A040(p) != 0) {
                    p->unk_35++;
                    p->score += row * 4;
                    o4 = func_8004FDF4();
                    if (o4 != NULL) {
                        o4->active = 1;
                        o4->type = 8;
                        o4->arg = 1;
                        o4->owner = p;
                    }
                } else {
                    p->score += row;
                }
            }
        }
        if ((D_801C1208 & 8) && p->unk_98 == 0 && cleared >= 2) {
            other->unk_AA += cleared;
        }
        if (lines != 0) {
            p->unk_25 = 0x28;
            p->unk_28 = 0x28;
            if (lines == 4) {
                p->unk_4C = lines;
                func_8003F028(0, 6, -1);
                p->flags |= 0x20;
            } else {
                p->unk_4C = lines;
                func_8003F028(0, 6, -1);
                p->flags |= 0x20;
            }
            break;
        }
        p->unk_25 = 0x3C;
        p->unk_28 = 0x19;
        break;
    case 0x28:
        if (p->flags & 8) {
            break;
        }
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (!(D_801C1208 & 3)) {
            p->unk_28--;
            if (p->flags & 0x800) {
                p->flags &= ~0x800;
                p->unk_25 = 0x32;
            } else if (p->unk_28 == 0) {
                p->unk_25 = 0x32;
                p->unk_4C &= 0x7FFFFFFF;
            }
        }
        break;
    case 0x32:
        lines = p->unk_4C;
        p->unk_25 = 0x3C;
        p->unk_28 = 0x19;
        p->unk_2A = 0;
        p->unk_3A = 0;
        if (lines != 0) {
            i = 1;
            do {
                if (lines & (1 << i)) {
                    for (j = i; j < 21; j++) {
                        for (n = 1; n < 11; n++) {
                            p->field[j][n] = p->field[j + 1][n];
                        }
                    }
                    for (n = 1; n < 11; n++) {
                        p->field[21][n] = 0;
                    }
                    lines &= ~(1 << i);
                    lines >>= 1;
                    p->unk_60++;
                } else {
                    i++;
                }
            } while (lines != 0);
            func_8003F028(0, 3, -1);
            p->unk_4C = 0;
        }
        for (i = 1; i < 21; i++) {
            for (j = 1; j < 11; j++) {
                if (p->field[i][j] & 0xF) {
                    break;
                }
            }
            if (j < 11) {
                break;
            }
        }
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if ((D_801C1208 & 8) && p->unk_98 != 0) {
            ch = func_8004ED18();
            if (ch != NULL) {
                ch->active = 1;
                ch->arg = p->unk_98;
                ch->owner = p;
            }
        }
        break;
    case 0x3C:
        if (!(p->flags & 8)) {
            if (p->flags & 0x10) {
                p->unk_24 = 2;
                break;
            }
            p->unk_28--;
            if (D_801C2128[p->unk_34] & 0xA000) {
                p->unk_3A++;
            } else {
                p->unk_3A = 0;
            }
        }
        if (p->unk_28 == 0) {
            p->unk_25 = 0x64;
            p->unk_2A = 0;
            p->flags &= ~0x20;
            if (!(p->flags & 0x100000)) {
                if (p->unk_62 < D_80073CC4[9]) {
                    p->unk_62++;
                }
            }
            if ((D_801C1208 & 8) && p->unk_62 >= 200) {
                p->unk_62 = 199;
            }
            if (D_801C0068.unk_03 == 0) {
                func_8001A3E0(p);
            }
        }
        break;
    case 0x46:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (D_801C1208 & 3) {
            break;
        }
        for (j = 20; j >= 2; j--) {
            for (n = 1; n < 11; n++) {
                p->field[j][n] = p->field[j - 1][n];
            }
        }
        for (n = 1; n < 11; n++) {
            p->field[1][n] = p->unk_2CC[0][n - 1] & 0xF;
        }
        for (j = 0; j < 7; j++) {
            for (n = 0; n < 10; n++) {
                p->unk_2CC[j][n] = p->unk_2CC[j + 1][n];
            }
        }
        for (n = 9; n >= 0; n--) {
            p->unk_2CC[7][n] = 0;
        }
        p->unk_25 = 0x50;
        p->unk_28 = 4;
        p->unk_AA--;
        func_8003F028(0, 4, -1);
        break;
    case 0x50:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (D_801C1208 & 3) {
            break;
        }
        if (!(p->flags & 8)) {
            p->unk_28--;
            if (p->unk_AA == 0) {
                if (p->unk_28 == 0) {
                    p->unk_25 = 0x51;
                    p->unk_28 = 0xF;
                }
                break;
            }
        }
        if (p->unk_28 == 0) {
            p->unk_25 = 0x46;
        }
        break;
    case 0x51:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (!(D_801C1208 & 3) && !(p->flags & 8)) {
            p->unk_28--;
            if (p->unk_28 == 0) {
                p->flags &= ~0x20;
                if (p->unk_28 == 0) {
                    p->unk_25 = 0x64;
                }
            }
        }
        break;
    case 0x6E:
        p->unk_28 = 1;
        p->unk_25++;
        p->unk_2A = 4;
        if (!(D_801C1208 & 0x100)) {
            SOUND_CLEAR_800();
        }
        func_8003EEA8(p->unk_34 + 6);
    case 0x6F:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (!(D_801C1208 & 3)) {
            if (!(D_801C1208 & 0x100)) {
                SOUND_CLEAR_800();
            }
            p->unk_25++;
            func_80019470(p);
            i = p->unk_28;
            for (j = 0; j < 11; j++) {
                if (p->field[i][j] != 0) {
                    p->field[i][j] = 1;
                }
            }
            p->unk_2A = 4;
        }
        break;
    case 0x70:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (!(D_801C1208 & 3)) {
            if (!(D_801C1208 & 0x100)) {
                SOUND_CLEAR_800();
            }
            if (D_801C2128[p->unk_34] & 0x800) {
                p->unk_2A = 1;
            }
            if (--p->unk_2A == 0) {
                if (++p->unk_28 >= 0x16) {
                    p->unk_25++;
                    p->unk_28 = 400;
                    if (D_801C1208 & 8) {
                        p->unk_25 = 0x75;
                        D_801C005C |= 0x80;
                    }
                } else {
                    p->unk_25 = 0x6F;
                }
            }
        }
        break;
    case 0x71:
        if (!(p->flags & 0x100000)) {
            p->unk_25++;
            p->unk_594 = func_80051E80(p->unk_34);
            func_80055EEC(p->unk_594, 0, 0x1A);
            if (func_8001A374(p) != 0) {
                rank = func_80051EB4(p);
                p->unk_594->unk_14 = rank;
                if (rank != 0) {
                    p->unk_594->unk_13 = 1;
                }
            } else {
                p->unk_594->unk_13 = 0;
            }
            if (!(D_801C1208 & 0x100)) {
                SOUND_CLEAR_800();
            }
        }
        break;
    case 0x72:
        if (!(D_801C1208 & 0x100)) {
            SOUND_CLEAR_800();
        }
        if (p->unk_594->unk_13 != 0 && func_80051F98(p->unk_594, p) != 0) {
            break;
        }
        p->unk_25++;
    case 0x73:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        k = D_801C1208;
        if (!(k & 3)) {
            if (!(k & 0x100)) {
                SOUND_CLEAR_800();
                if (p->unk_24 & 0x100) {
                    D_801C005C = 0;
                }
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
    case 0x74:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
            break;
        }
        if (D_801C1208 & 3) {
            break;
        }
        if (!(D_801C1208 & 0x100)) {
            SOUND_CLEAR_800();
        }
        func_8001A664(p);
        if (D_801C2128[p->unk_34] & 0x800) {
            p->unk_28 = 1;
        }
        if (!(D_801C1208 & 8)) {
            if (--p->unk_28 == 0) {
                p->unk_24 = 1;
                p->unk_25 = 0;
                for (i = 0; i < 6; i++) {
                    D_80172328[i][p->unk_34] = 0;
                }
                p->unk_62 = 0;
                if (p->unk_34 == 0) {
                    i = 0x400;
                    D_801C005C &= ~0x200;
                } else {
                    i = 0x200;
                    D_801C005C &= ~0x400;
                }
                if (!(D_801C1208 & 0x100)) {
                    if (D_801C1208 & i) {
                        D_801C005C |= 0x800;
                    } else {
                        SOUND_CLEAR_800();
                    }
                }
                D_801C005C |= 0x80;
                p->flags &= ~0x80000;
                if (p->flags & 0x8000) {
                    if (func_8001A374(p) != 0) {
                        D_80179778 += p->unk_54;
                        func_8002F078();
                    }
                } else if (func_8001A374(p) != 0) {
                    D_801C42A8 += p->unk_54;
                    func_8002EF7C();
                }
                func_8001A320(p);
                func_80048ECC(p->unk_34);
                break;
            }
        }
        if (D_8017976C & 2) {
            D_8012AF70[p->unk_34][D_80179770].clut = 0x43E;
        } else {
            D_8012AF70[p->unk_34][D_80179770].clut = 0x47E;
        }
        func_8005018C(D_80179768 + 0x80, &D_8012AF70[p->unk_34][D_80179770]);
        break;
    case 0x75:
        if (p->flags & 0x10) {
            p->unk_24 = 2;
        }
        break;
    }
}

void func_800155B4(void) {
    Piece pc;
    s32 i;
    PlayerState *p;

    if (D_801C0068.unk_03 != 0) {
        p = &D_80176938[0];
        func_80015BCC(p);
        if (p->flags & 1) {
            func_80018DD8(p, &pc);
            func_80017B74(&pc, &D_80120FF0[0], p);
            func_80018E4C(p, &pc);
            func_800181F4(&pc, &D_80122310[0], p);
        }
        func_80016084(p, &D_800E8370[0], &D_800F3F00[0], D_80124B70[0][D_80179770]);
    } else if (D_801C1208 & 0x100) {
        for (i = 0; i < 2; i++) {
            p = &D_80176938[i];
            func_80015BCC(p);
            if (p->flags & 1) {
                func_80018DD8(p, &pc);
                func_80017B74(&pc, &D_80120FF0[i], p);
                func_80018E4C(p, &pc);
                func_800181F4(&pc, &D_80122310[i], p);
                if ((p->flags & 0x410000) == 0x400000) {
                    func_80018E98(p, &pc);
                    func_80018808(&pc, &D_80123630[i], p);
                }
            }
            func_80016084(p, &D_800E8370[i], &D_800F3F00[i], D_80124B70[i][D_80179770]);
        }
    } else if (D_801C1208 & 8) {
        for (i = 0; i < 2; i++) {
            p = &D_80176938[i];
            func_80015BCC(p);
            if (p->flags & 1) {
                func_80018DD8(p, &pc);
                func_80017B74(&pc, &D_80120FF0[i], p);
                func_80018E4C(p, &pc);
                func_800181F4(&pc, &D_80122310[i], p);
                if ((p->flags & 0x410000) == 0x400000) {
                    func_80018E98(p, &pc);
                    func_80018808(&pc, &D_80123630[i], p);
                }
            }
            func_80016084(p, &D_800E8370[i], &D_800F3F00[i], D_80124B70[i][D_80179770]);
        }
    } else if (D_801C1208 & 0x8000) {
        for (i = 0; i < 2; i++) {
            p = &D_80176938[i];
            func_80015BCC(p);
            if (p->flags & 1) {
                func_80018DD8(p, &pc);
                func_80017B74(&pc, &D_80120FF0[i], p);
                func_80018E4C(p, &pc);
                func_800181F4(&pc, &D_80122310[i], p);
                if ((p->flags & 0x410000) == 0x400000) {
                    func_80018E98(p, &pc);
                    func_80018808(&pc, &D_80123630[i], p);
                }
            }
            func_80016084(p, &D_800E8370[i], &D_800F3F00[i], D_80124B70[i][D_80179770]);
        }
    } else if (D_801C1208 & 0x400) {
        p = &D_80176EE0;
        func_80015BCC(p);
        if (p->flags & 1) {
            func_80018DD8(p, &pc);
            func_80017B74(&pc, &D_8012197C, p);
            func_80018E4C(p, &pc);
            func_800181F4(&pc, &D_80122C9C, p);
            if ((p->flags & 0x410000) == 0x400000) {
                func_80018E98(p, &pc);
                func_80018808(&pc, &D_80123FBC, p);
            }
        }
        func_80016084(p, &D_800EE138, &D_80105E88, D_80127D70[D_80179770]);
    } else {
        p = &D_80176938[0];
        func_80015BCC(p);
        if (p->flags & 1) {
            func_80018DD8(p, &pc);
            func_80017B74(&pc, &D_80120FF0[0], p);
            func_80018E4C(p, &pc);
            func_800181F4(&pc, &D_80122310[0], p);
            if ((p->flags & 0x410000) == 0x400000) {
                func_80018E98(p, &pc);
                func_80018808(&pc, &D_80123630[0], p);
            }
        }
        func_80016084(p, &D_800E8370[0], &D_800F3F00[0], D_80124B70[0][D_80179770]);
    }
}

void func_80015BCC(PlayerState *p) {
    SVECTOR *rot = SCRATCH_ROT;

    func_80031010(0);
    if (D_801C0068.unk_03 != 0) {
        func_80031210(-0xAF, 0, 0);
    } else if (D_801C1208 & 0x8000) {
        if (p->flags & 0x10000000) {
            func_80031210(D_80172300.unk_18[p->unk_34] >> 12, 0x134, 0);
        } else {
            func_80031210(D_80172300.unk_18[p->unk_34] >> 12, 0, 0);
        }
    } else if (!(D_801C1208 & 0x108)) {
        if (p->flags & 0x10000000) {
            func_80031210(0, 0x134, 0);
        } else {
            func_80031210(0, 0, 0);
        }
    } else {
        switch (p->unk_34) {
        case 0:
            if (p->flags & 0x10000000) {
                func_80031210(-0xAF, D_80172300.unk_20 + 0x134, 0);
            } else {
                func_80031210(-0xAF, D_80172300.unk_20, 0);
            }
            break;
        case 1:
            if (p->flags & 0x10000000) {
                func_80031210(0xAF, D_80172300.unk_22 + 0x134, 0);
            } else {
                func_80031210(0xAF, D_80172300.unk_22, 0);
            }
            break;
        }
    }
    func_80031210(p->unk_90[0], p->unk_90[1], p->unk_90[2]);
    func_80031384(p->unk_88);
    func_80031210(p->unk_80[0], p->unk_80[1], p->unk_80[2]);
    rot->vx = p->unk_78[0];
    rot->vy = p->unk_78[1];
    rot->vz = p->unk_78[2];
    if (p->flags & 0x10000000) {
        rot->vz += 0x800;
    }
    func_80031384(rot);
    func_80031250(p->unk_5A4, p->unk_5A6, 100);
    func_8006038C(D_801C2150, D_801C1218, (MATRIX *)p);
}

void func_80015DF8(PlayerState *p, CellList *cl, BarList *bl) {
    s32 i;
    s32 j;
    CellPrim *cell;
    BarPrim *bar;
    DR_TPAGE *tp;

    cell = cl->cells;
    cl->unk_02 = 0x2C;
    for (i = 0; i < 200; i++, cell++) {
        for (j = 0; j < 2; j++) {
            POLY_FT4 *prim = &cell->prim[j];

            func_800588D0(prim);
            func_8005881C(prim, 0);
            func_80058844(prim, 0);
            prim->tpage = func_8005863C(0, 2, 0x140, 0);
            prim->u0 = 8;
            prim->v0 = 8;
            prim->u1 = 16;
            prim->v1 = 8;
            prim->u2 = 8;
            prim->v2 = 16;
            prim->u3 = 16;
            prim->v3 = 16;
        }
    }
    cell->prim[0].tag = -1;
    bl->unk_02 = 0x28;
    bar = bl->bars;
    for (i = 0; i < 800; i++, bar++) {
        for (j = 0; j < 2; j++) {
            func_800588BC(&bar->prim[j]);
            func_8005881C(&bar->prim[j], 0);
        }
    }
    bar->prim[0].tag = -1;
    func_80017060(p, &D_80117E10[p->unk_34]);
    i = p->unk_34;
    tp = D_8012B010[i];
    func_80058A40(tp, 1, 0, 0x40);
    tp[1] = tp[0];
}

void func_80015FC0(LinePrim *prim) {
    s32 sz0;
    s32 sz1;

    gte_ldv0((SVECTOR *)0x1F800000);
    gte_rtps();
    gte_ldv0((SVECTOR *)0x1F800008);
    gte_stsz(&sz0);
    gte_stsxy(&prim->xy0);
    gte_rtps();
    gte_stsz(&sz1);
    gte_stsxy(&prim->xy1);
    sz0 = (sz0 + sz1) >> 4;
    if (sz0 >= 49 && sz0 < 1024) {
        func_8005018C(&(*(u32 * *)&D_80179768)[sz0 + 0x20], prim);
    }
}

void func_80016084(PlayerState *p, CellModel *cellModel, BarModel *barModel, LinePrim *line) {
    s32 sz0;
    s32 sz1;
    s32 i;
    s32 j;
    PrimHeader *cellHdr;
    PrimHeader *barHdr;
    CellPrim_2 *cell;
    BarPrim_2 *bar;
    POLY_FT4 *ft;
    POLY_F4 *f;
    SVECTOR *sv;
    s32 front;
    s32 left;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    s32 c;
    u8 item;
    u8 u;
    u8 v;
    u16 clut;
    u8 pal;
    u8 alpha;

    alpha = D_80179764[p->unk_34] * 255 / 100;
    func_80060C3C(p);
    func_80060CCC(p);
    sv = (SVECTOR *)0x1F800000;
    D_80185BC8->vx = 0;
    D_80185BC8->vy = 100;
    D_80185BC8->vz = 0;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy(D_80176924);
    D_80185BC8->vx = 100;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy(D_80176928);
    D_80185BC8->vy = 0;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy(D_8017692C);
    front = func_80060F9C(*D_80176924, *D_80176928, *D_8017692C) >= 0;
    D_80185BC8->vx = 0;
    D_80185BC8->vy = 100;
    D_80185BC8->vz = 0;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy(D_80176924);
    D_80185BC8->vz = 100;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy(D_80176928);
    D_80185BC8->vy = 0;
    gte_ldv0(D_80185BC8);
    gte_rtps();
    gte_stsxy(D_8017692C);
    y0 = 14;
    y1 = 28;
    left = func_80060F9C(*D_80176924, *D_80176928, *D_8017692C) >= 0;
    cell = cellModel->cells;
    cellHdr = &cellModel->hdr;
    bar = barModel->bars;
    barHdr = &barModel->hdr;
    pal = p->unk_34 * 3;
    for (i = 1; i < 21; i++) {
        x0 = -70;
        x1 = -56;
        for (j = 1; j < 11; j++) {
            c = p->field[i][j];
            if (c & 0x100) {
                item = D_800721CC[((c >> 11) & 0x1F) - 1];
            } else {
                item = 0;
            }
            if (c != 0 && !(c & 0x200)) {
                ft = &cell->prim[D_80179770];
                if (front) {
                    cell->v[0].vx = x0;
                    cell->v[0].vy = y1;
                    cell->v[0].vz = 5;
                    cell->v[1].vx = x1;
                    cell->v[1].vy = y1;
                    cell->v[1].vz = 5;
                    cell->v[2].vx = x0;
                    cell->v[2].vy = y0;
                    cell->v[2].vz = 5;
                    cell->v[3].vx = x1;
                    cell->v[3].vy = y0;
                    cell->v[3].vz = 5;
                    ft->r0 = ft->g0 = ft->b0 = 0x46;
                } else {
                    cell->v[0].vx = x1;
                    cell->v[0].vy = y1;
                    cell->v[0].vz = -5;
                    cell->v[1].vx = x0;
                    cell->v[1].vy = y1;
                    cell->v[1].vz = -5;
                    cell->v[2].vx = x1;
                    cell->v[2].vy = y0;
                    cell->v[2].vz = -5;
                    cell->v[3].vx = x0;
                    cell->v[3].vy = y0;
                    cell->v[3].vz = -5;
                    ft->r0 = ft->g0 = ft->b0 = 0x60;
                }
                v = 10;
                switch (c & 0xF0) {
                case 0x10:
                    u = 10;
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) | 1;
                    break;
                case 0x20:
                    u = 50;
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) | 9;
                    break;
                case 0x30:
                    u = 70;
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) | 10;
                    break;
                default:
                    u = 10;
                    if (p->flags & 0x20000000) {
                        clut = (((item >> 1) + (pal + 0x1F8)) << 6) | 1;
                    } else {
                        clut = (((item >> 1) + (pal + 0x1F8)) << 6) | (c & 0xF);
                    }
                    break;
                }
                if (item != 0) {
                    c = (c >> 11) & 0x1F;
                    c--;
                    u = D_800721A4[c][0] + 10;
                    v = D_800721A4[c][1] + 10;
                }
                if ((p->flags & 0x1000) && (c & 0xF) == D_801859B8[p->unk_34]) {
                    u = 10;
                    v = 50;
                    clut = ((pal + 0x1F8) << 6) + 1;
                }
                ft->clut = clut;
                if (p->flags & 0x10000000) {
                    if (p->unk_88[2] != 0x800) {
                        ft->u0 = u - 1;
                        ft->v0 = v - 1;
                        ft->u1 = u + 7;
                        ft->v1 = v - 1;
                        ft->u2 = u - 1;
                        ft->v2 = v + 7;
                        ft->u3 = u + 7;
                        ft->v3 = v + 7;
                    } else {
                        ft->u0 = u;
                        ft->v0 = v;
                        ft->u1 = u + 8;
                        ft->v1 = v;
                        ft->u2 = u;
                        ft->v2 = v + 8;
                        ft->u3 = u + 8;
                        ft->v3 = v + 8;
                    }
                } else {
                    if (p->unk_88[2] == -0x800) {
                        ft->u0 = u - 1;
                        ft->v0 = v - 1;
                        ft->u1 = u + 7;
                        ft->v1 = v - 1;
                        ft->u2 = u - 1;
                        ft->v2 = v + 7;
                        ft->u3 = u + 7;
                        ft->v3 = v + 7;
                    } else {
                        ft->u0 = u;
                        ft->v0 = v;
                        ft->u1 = u + 8;
                        ft->v1 = v;
                        ft->u2 = u;
                        ft->v2 = v + 8;
                        ft->u3 = u + 8;
                        ft->v3 = v + 8;
                    }
                }
                cell++;
                if (p->field[i + 1][j] == 0) {
                    bar->v[0].vx = x1;
                    bar->v[0].vy = y1;
                    bar->v[0].vz = 5;
                    bar->v[1].vx = x0;
                    bar->v[1].vy = y1;
                    bar->v[1].vz = 5;
                    bar->v[2].vx = x1;
                    bar->v[2].vy = y1;
                    bar->v[2].vz = -5;
                    bar->v[3].vx = x0;
                    bar->v[3].vy = y1;
                    bar->v[3].vz = -5;
                    f = &bar->prim[D_80179770];
                    bar++;
                    f->r0 = f->g0 = f->b0 = 0x40;
                    f->code &= ~2;
                }
                if (p->field[i - 1][j] == 0) {
                    bar->v[0].vx = x1;
                    bar->v[0].vy = y0;
                    bar->v[0].vz = -5;
                    bar->v[1].vx = x0;
                    bar->v[1].vy = y0;
                    bar->v[1].vz = -5;
                    bar->v[2].vx = x1;
                    bar->v[2].vy = y0;
                    bar->v[2].vz = 5;
                    bar->v[3].vx = x0;
                    bar->v[3].vy = y0;
                    bar->v[3].vz = 5;
                    f = &bar->prim[D_80179770];
                    bar++;
                    f->r0 = f->g0 = f->b0 = 8;
                    f->code &= ~2;
                }
                if (left) {
                    if (p->field[i][j - 1] == 0) {
                        bar->v[0].vx = x0;
                        bar->v[0].vy = y1;
                        bar->v[0].vz = -5;
                        bar->v[1].vx = x0;
                        bar->v[1].vy = y1;
                        bar->v[1].vz = 5;
                        bar->v[2].vx = x0;
                        bar->v[2].vy = y0;
                        bar->v[2].vz = -5;
                        bar->v[3].vx = x0;
                        bar->v[3].vy = y0;
                        bar->v[3].vz = 5;
                        f = &bar->prim[D_80179770];
                        bar++;
                        f->r0 = f->g0 = f->b0 = 0x10;
                        f->code &= ~2;
                    }
                } else if (p->field[i][j + 1] == 0) {
                    bar->v[0].vx = x1;
                    bar->v[0].vy = y1;
                    bar->v[0].vz = 5;
                    bar->v[1].vx = x1;
                    bar->v[1].vy = y1;
                    bar->v[1].vz = -5;
                    bar->v[2].vx = x1;
                    bar->v[2].vy = y0;
                    bar->v[2].vz = 5;
                    bar->v[3].vx = x1;
                    bar->v[3].vy = y0;
                    bar->v[3].vz = -5;
                    f = &bar->prim[D_80179770];
                    bar++;
                    f->r0 = f->g0 = f->b0 = 0x20;
                    f->code &= ~2;
                }
            } else if ((((p->unk_34 == 0) ? (D_801C1208 & 0x200) : (D_801C1208 & 0x400)) && (p->flags & 1)) || D_801C0068.unk_03 != 0) {
                if (!(p->flags & 0x10000)) {
                    if (p->field[i + 1][j] != 0 && i - 1 < 21) {
                        sv[0].vx = x0;
                        sv[0].vy = y1;
                        sv[0].vz = 5;
                        sv[1].vx = x1;
                        sv[1].vy = y1;
                        sv[1].vz = 5;
                        func_8005881C(line, 0);
                        gte_ldv0((SVECTOR *)0x1F800000);
                        gte_rtps();
                        gte_ldv0((SVECTOR *)0x1F800008);
                        gte_stsz(&sz0);
                        gte_stsxy(&line->xy0);
                        gte_rtps();
                        gte_stsz(&sz1);
                        gte_stsxy(&line->xy1);
                        sz0 = (sz0 + sz1) >> 4;
                        if (sz0 >= 49 && sz0 < 1024) {
                            func_8005018C(&(*(u32 * *)&D_80179768)[sz0 + 0x20], line);
                        }
                        line++;
                    }
                    if (p->field[i - 1][j] != 0 && i - 1 > 0) {
                        sv[0].vx = x0;
                        sv[0].vy = y0;
                        sv[0].vz = 5;
                        sv[1].vx = x1;
                        sv[1].vy = y0;
                        sv[1].vz = 5;
                        func_8005881C(line, 0);
                        gte_ldv0((SVECTOR *)0x1F800000);
                        gte_rtps();
                        gte_ldv0((SVECTOR *)0x1F800008);
                        gte_stsz(&sz0);
                        gte_stsxy(&line->xy0);
                        gte_rtps();
                        gte_stsz(&sz1);
                        gte_stsxy(&line->xy1);
                        sz0 = (sz0 + sz1) >> 4;
                        if (sz0 >= 49 && sz0 < 1024) {
                            func_8005018C(&(*(u32 * *)&D_80179768)[sz0 + 0x20], line);
                        }
                        line++;
                    }
                    if (p->field[i][j - 1] != 0 && j - 1 > 0) {
                        if (i == 1) {
                            sv[0].vx = x0;
                            sv[0].vy = y1;
                            sv[0].vz = 5;
                            sv[1].vx = x0;
                            sv[1].vy = y0 + 2;
                            sv[1].vz = 5;
                        } else {
                            sv[0].vx = x0;
                            sv[0].vy = y1;
                            sv[0].vz = 5;
                            sv[1].vx = x0;
                            sv[1].vy = y0;
                            sv[1].vz = 5;
                        }
                        func_8005881C(line, 0);
                        gte_ldv0((SVECTOR *)0x1F800000);
                        gte_rtps();
                        gte_ldv0((SVECTOR *)0x1F800008);
                        gte_stsz(&sz0);
                        gte_stsxy(&line->xy0);
                        gte_rtps();
                        gte_stsz(&sz1);
                        gte_stsxy(&line->xy1);
                        sz0 = (sz0 + sz1) >> 4;
                        if (sz0 >= 49 && sz0 < 1024) {
                            func_8005018C(&(*(u32 * *)&D_80179768)[sz0 + 0x20], line);
                        }
                        line++;
                    }
                    if (p->field[i][j + 1] != 0 && j + 1 < 11) {
                        if (i == 1) {
                            sv[0].vx = x1;
                            sv[0].vy = y1;
                            sv[0].vz = 5;
                            sv[1].vx = x1;
                            sv[1].vy = y0 + 2;
                            sv[1].vz = 5;
                        } else {
                            sv[0].vx = x1;
                            sv[0].vy = y1;
                            sv[0].vz = 5;
                            sv[1].vx = x1;
                            sv[1].vy = y0;
                            sv[1].vz = 5;
                        }
                        func_8005881C(line, 0);
                        gte_ldv0((SVECTOR *)0x1F800000);
                        gte_rtps();
                        gte_ldv0((SVECTOR *)0x1F800008);
                        gte_stsz(&sz0);
                        gte_stsxy(&line->xy0);
                        gte_rtps();
                        gte_stsz(&sz1);
                        gte_stsxy(&line->xy1);
                        sz0 = (sz0 + sz1) >> 4;
                        if (sz0 >= 49 && sz0 < 1024) {
                            func_8005018C(&(*(u32 * *)&D_80179768)[sz0 + 0x20], line);
                        }
                        line++;
                    }
                }
            }
            x0 = x1;
            x1 += 14;
        }
        y0 = y1;
        y1 += 14;
    }
    if (front) {
        bar->v[0].vx = -70;
        bar->v[0].vy = 294;
        bar->v[0].vz = 0;
        bar->v[1].vx = 70;
        bar->v[1].vy = 294;
        bar->v[1].vz = 0;
        bar->v[2].vx = -70;
        bar->v[2].vy = 14;
        bar->v[2].vz = 0;
        bar->v[3].vx = 70;
        bar->v[3].vy = 14;
        bar->v[3].vz = 0;
    } else {
        bar->v[0].vx = 70;
        bar->v[0].vy = 294;
        bar->v[0].vz = 0;
        bar->v[1].vx = -70;
        bar->v[1].vy = 294;
        bar->v[1].vz = 0;
        bar->v[2].vx = 70;
        bar->v[2].vy = 14;
        bar->v[2].vz = 0;
        bar->v[3].vx = -70;
        bar->v[3].vy = 14;
        bar->v[3].vz = 0;
    }
    i = cell - cellModel->cells;
    f = &bar->prim[D_80179770];
    f->r0 = f->g0 = f->b0 = alpha;
    f->code |= 2;
    cellHdr->count = i;
    bar++;
    if (i != 0) {
        func_80050BD0(cellModel, (*(u32 * *)&D_80179768) + 0x20, D_80179770);
    }
    j = bar - barModel->bars;
    barHdr->count = j;
    if (j != 0) {
        func_80050BD0(barModel, (*(u32 * *)&D_80179768) + 0x30, D_80179770);
    }
    func_8005018C((*(u32 * *)&D_80179768) + 0x9C, ((u8 (*)[2][8])&D_8012B010)[p->unk_34][D_80179770]);
    func_800174B8(p, ((u8 (*)[0x48EC])&D_80117E10)[p->unk_34]);
}

void func_80017060(s32 arg0, PrimHeader *hdr) {
    BarPrim_2 *bar;
    FacePrim *face;
    s32 i;
    s32 j;

    bar = (BarPrim_2 *)(hdr + 1);
    hdr->count = 8;
    hdr->type = 0x28;
    for (i = 8; i < 16; bar++, i++) {
        for (j = 0; j < 2; j++) {
            func_800588BC(&bar->prim[j]);
            func_8005881C(&bar->prim[j], 0);
        }
        bar->v[0].vx = D_80072024[i][0][0];
        bar->v[0].vy = D_80072024[i][0][1];
        bar->v[0].vz = D_80072024[i][0][2];
        bar->v[1].vx = D_80072024[i][1][0];
        bar->v[1].vy = D_80072024[i][1][1];
        bar->v[1].vz = D_80072024[i][1][2];
        bar->v[2].vx = D_80072024[i][2][0];
        bar->v[2].vy = D_80072024[i][2][1];
        bar->v[2].vz = D_80072024[i][2][2];
        bar->v[3].vx = D_80072024[i][3][0];
        bar->v[3].vy = D_80072024[i][3][1];
        bar->v[3].vz = D_80072024[i][3][2];
    }
    hdr = (PrimHeader *)bar;
    face = (FacePrim *)(hdr + 1);
    hdr->count = 8;
    hdr->type = 0x38;
    for (i = hdr->count; i != 0; i--, face++) {
        for (j = 0; j < 2; j++) {
            func_800588E4(&face->prim[j]);
            func_8005881C(&face->prim[j], 0);
        }
    }
    face->prim[0].tag = -1;
    face = (FacePrim *)(hdr + 1);
    for (i = hdr->count / 2; i != 0; i--) {
        for (j = 0; j < 2; j++) {
            face->prim[j].r0 = 0xFA;
            face->prim[j].g0 = 0xFA;
            face->prim[j].b0 = 0xFA;
            face->prim[j].r1 = 0x96;
            face->prim[j].g1 = 0x96;
            face->prim[j].b1 = 0x9B;
            face->prim[j].r2 = 0x82;
            face->prim[j].g2 = 0x82;
            face->prim[j].b2 = 0x87;
            face->prim[j].r3 = 0x64;
            face->prim[j].g3 = 0x64;
            face->prim[j].b3 = 0x69;
        }
        face++;
        for (j = 0; j < 2; j++) {
            face->prim[j].r0 = 0x96;
            face->prim[j].g0 = 0x96;
            face->prim[j].b0 = 0x96;
            face->prim[j].r1 = 0x5A;
            face->prim[j].g1 = 0x5A;
            face->prim[j].b1 = 0x5A;
            face->prim[j].r2 = 0x50;
            face->prim[j].g2 = 0x50;
            face->prim[j].b2 = 0x50;
            face->prim[j].r3 = 0x32;
            face->prim[j].g3 = 0x32;
            face->prim[j].b3 = 0x32;
        }
        face++;
    }
    face = (FacePrim *)(hdr + 1);
    face->v[0].vx = -70;
    face->v[0].vy = 14;
    face->v[0].vz = 5;
    face->v[1].vx = 70;
    face->v[1].vy = 14;
    face->v[1].vz = 5;
    face->v[2].vx = -80;
    face->v[2].vy = 4;
    face->v[2].vz = 5;
    face->v[3].vx = 80;
    face->v[3].vy = 4;
    face->v[3].vz = 5;
    face = (FacePrim *)(hdr + 1) + 1;
    face->v[0].vx = 70;
    face->v[0].vy = 14;
    face->v[0].vz = -5;
    face->v[1].vx = -70;
    face->v[1].vy = 14;
    face->v[1].vz = -5;
    face->v[2].vx = 80;
    face->v[2].vy = 4;
    face->v[2].vz = -5;
    face->v[3].vx = -80;
    face->v[3].vy = 4;
    face->v[3].vz = -5;
    face = (FacePrim *)(hdr + 1) + 2;
    face->v[0].vx = -80;
    face->v[0].vy = 304;
    face->v[0].vz = 5;
    face->v[1].vx = 80;
    face->v[1].vy = 304;
    face->v[1].vz = 5;
    face->v[2].vx = -70;
    face->v[2].vy = 294;
    face->v[2].vz = 5;
    face->v[3].vx = 70;
    face->v[3].vy = 294;
    face->v[3].vz = 5;
    face = (FacePrim *)(hdr + 1) + 3;
    face->v[0].vx = 80;
    face->v[0].vy = 304;
    face->v[0].vz = -5;
    face->v[1].vx = -80;
    face->v[1].vy = 304;
    face->v[1].vz = -5;
    face->v[2].vx = 70;
    face->v[2].vy = 294;
    face->v[2].vz = -5;
    face->v[3].vx = -70;
    face->v[3].vy = 294;
    face->v[3].vz = -5;
    face = (FacePrim *)(hdr + 1) + 4;
    face->v[0].vx = -80;
    face->v[0].vy = 304;
    face->v[0].vz = 5;
    face->v[1].vx = -70;
    face->v[1].vy = 294;
    face->v[1].vz = 5;
    face->v[2].vx = -80;
    face->v[2].vy = 4;
    face->v[2].vz = 5;
    face->v[3].vx = -70;
    face->v[3].vy = 14;
    face->v[3].vz = 5;
    face = (FacePrim *)(hdr + 1) + 5;
    face->v[0].vx = -70;
    face->v[0].vy = 294;
    face->v[0].vz = -5;
    face->v[1].vx = -80;
    face->v[1].vy = 304;
    face->v[1].vz = -5;
    face->v[2].vx = -70;
    face->v[2].vy = 14;
    face->v[2].vz = -5;
    face->v[3].vx = -80;
    face->v[3].vy = 4;
    face->v[3].vz = -5;
    face = (FacePrim *)(hdr + 1) + 6;
    face->v[0].vx = 70;
    face->v[0].vy = 294;
    face->v[0].vz = 5;
    face->v[1].vx = 80;
    face->v[1].vy = 304;
    face->v[1].vz = 5;
    face->v[2].vx = 70;
    face->v[2].vy = 14;
    face->v[2].vz = 5;
    face->v[3].vx = 80;
    face->v[3].vy = 4;
    face->v[3].vz = 5;
    face = (FacePrim *)(hdr + 1) + 7;
    face->v[0].vx = 80;
    face->v[0].vy = 304;
    face->v[0].vz = -5;
    face->v[1].vx = 70;
    face->v[1].vy = 294;
    face->v[1].vz = -5;
    face->v[2].vx = 80;
    face->v[2].vy = 4;
    face->v[2].vz = -5;
    face->v[3].vx = 70;
    face->v[3].vy = 14;
    face->v[3].vz = -5;
}

void func_800174B8(PlayerState *p, PrimHeader *model) {
    PrimHeader *hdr;
    BarPrim_2 *bar;
    FacePrim *face;
    s32 mode;
    s32 i;
    s32 j;
    s32 c;
    POLY_G4 *pp;

    mode = func_80049EE4() != 0;
    if (func_80049F24(p->other) != 0) {
        mode = 2;
    }
    if (p->unk_AB == 0xF || p->unk_AB == 0x11) {
        mode = 3;
    }
    hdr = model;
    bar = (BarPrim_2 *)(hdr + 1);
    hdr->count = 8;
    hdr->type = 0x28;
    for (i = 8; i < 16; bar++, i++) {
    }
    hdr = (PrimHeader *)bar;
    face = (FacePrim *)(hdr + 1);
    hdr->count = 8;
    hdr->type = 0x38;
    for (i = hdr->count / 2; i != 0; i--) {
        for (j = 0; j < 2; j++) {
            pp = &face->prim[j];
            switch (mode) {
            case 0:
                    c = pp->r0; c += (0xFA - c) >> 1; pp->r0 = c;
                    c = pp->g0; c += (0xFA - c) >> 1; pp->g0 = c;
                    c = pp->b0; c += (0xFA - c) >> 1; pp->b0 = c;
                    c = pp->r1; c += (0x96 - c) >> 1; pp->r1 = c;
                    c = pp->g1; c += (0x96 - c) >> 1; pp->g1 = c;
                    c = pp->b1; c += (0x9B - c) >> 1; pp->b1 = c;
                    c = pp->r2; c += (0x82 - c) >> 1; pp->r2 = c;
                    c = pp->g2; c += (0x82 - c) >> 1; pp->g2 = c;
                    c = pp->b2; c += (0x87 - c) >> 1; pp->b2 = c;
                    c = pp->r3; c += (0x64 - c) >> 1; pp->r3 = c;
                    c = pp->g3; c += (0x64 - c) >> 1; pp->g3 = c;
                    c = pp->b3; c += (0x69 - c) >> 1; pp->b3 = c;
                break;
            case 1:
                    pp->r0 = 0x7D;
                    pp->g0 = 0x7D;
                    pp->b0 = 0xFA;
                    pp->r1 = 0x4B;
                    pp->g1 = 0x4B;
                    pp->b1 = 0x9B;
                    pp->r2 = 0x41;
                    pp->g2 = 0x41;
                    pp->b2 = 0x87;
                    pp->r3 = 0x32;
                    pp->g3 = 0x32;
                    pp->b3 = 0x69;
                break;
            case 2:
                    pp->r0 = 0xFA;
                    pp->g0 = 0x7D;
                    pp->b0 = 0x7D;
                    pp->r1 = 0x96;
                    pp->g1 = 0x4B;
                    pp->b1 = 0x4D;
                    pp->r2 = 0x82;
                    pp->g2 = 0x41;
                    pp->b2 = 0x43;
                    pp->r3 = 0x64;
                    pp->g3 = 0x32;
                    pp->b3 = 0x34;
                break;
            case 3:
                    pp->r0 = 0x7D;
                    pp->g0 = 0xFA;
                    pp->b0 = 0x7D;
                    pp->r1 = 0x4B;
                    pp->g1 = 0x96;
                    pp->b1 = 0x4D;
                    pp->r2 = 0x41;
                    pp->g2 = 0x82;
                    pp->b2 = 0x43;
                    pp->r3 = 0x32;
                    pp->g3 = 0x64;
                    pp->b3 = 0x34;
                break;
            }
        }
        face++;
        for (j = 0; j < 2; j++) {
            pp = &face->prim[j];
            switch (mode) {
            case 0:
                    c = pp->r0; c += (0x96 - c) >> 1; pp->r0 = c;
                    c = pp->g0; c += (0x96 - c) >> 1; pp->g0 = c;
                    c = pp->b0; c += (0x96 - c) >> 1; pp->b0 = c;
                    c = pp->r1; c += (0x5A - c) >> 1; pp->r1 = c;
                    c = pp->g1; c += (0x5A - c) >> 1; pp->g1 = c;
                    c = pp->b1; c += (0x5A - c) >> 1; pp->b1 = c;
                    c = pp->r2; c += (0x50 - c) >> 1; pp->r2 = c;
                    c = pp->g2; c += (0x50 - c) >> 1; pp->g2 = c;
                    c = pp->b2; c += (0x50 - c) >> 1; pp->b2 = c;
                    c = pp->r3; c += (0x32 - c) >> 1; pp->r3 = c;
                    c = pp->g3; c += (0x32 - c) >> 1; pp->g3 = c;
                    c = pp->b3; c += (0x32 - c) >> 1; pp->b3 = c;
                break;
            case 1:
                    pp->r0 = 0x4B;
                    pp->g0 = 0x4B;
                    pp->b0 = 0x96;
                    pp->r1 = 0x2D;
                    pp->g1 = 0x2D;
                    pp->b1 = 0x5A;
                    pp->r2 = 0x28;
                    pp->g2 = 0x28;
                    pp->b2 = 0x50;
                    pp->r3 = 0x19;
                    pp->g3 = 0x19;
                    pp->b3 = 0x32;
                break;
            case 2:
                    pp->r0 = 0x96;
                    pp->g0 = 0x4B;
                    pp->b0 = 0x4B;
                    pp->r1 = 0x5A;
                    pp->g1 = 0x2D;
                    pp->b1 = 0x2D;
                    pp->r2 = 0x50;
                    pp->g2 = 0x28;
                    pp->b2 = 0x28;
                    pp->r3 = 0x32;
                    pp->g3 = 0x19;
                    pp->b3 = 0x19;
                break;
            case 3:
                    pp->r0 = 0x4B;
                    pp->g0 = 0x96;
                    pp->b0 = 0x4B;
                    pp->r1 = 0x2D;
                    pp->g1 = 0x5A;
                    pp->b1 = 0x2D;
                    pp->r2 = 0x28;
                    pp->g2 = 0x50;
                    pp->b2 = 0x28;
                    pp->r3 = 0x19;
                    pp->g3 = 0x32;
                    pp->b3 = 0x19;
                break;
            }
        }
        face++;
    }
    func_80050BD0(model, D_80179768 + 0x80, D_80179770);
}

void func_80017A24(Panel_2 *panel) {
    s32 i;
    s32 j;
    PanelCell *cell;
    PanelBar *bar;

    panel->cell_w = 8;
    panel->cell_h = 0x2C;
    cell = panel->cells;
    for (i = 0; i < 8; i++, cell++) {
        for (j = 0; j < 2; j++) {
            POLY_FT4 *p = &cell->prim[j];

            func_800588D0(p);
            func_8005881C(p, 0);
            func_80058844(p, 0);
            p->tpage = func_8005863C(0, 2, 0x140, 0);
            p->u0 = 8;
            p->v0 = 8;
            p->u1 = 16;
            p->v1 = 8;
            p->u2 = 8;
            p->v2 = 16;
            p->u3 = 16;
            p->v3 = 16;
        }
    }
    panel->bar_w = 16;
    panel->bar_h = 0x28;
    bar = panel->bars;
    for (i = 0; i < 16; i++, bar++) {
        for (j = 0; j < 2; j++) {
            func_800588BC(&bar->prim[j]);
            func_8005881C(&bar->prim[j], 0);
        }
    }
    bar->prim[0].tag = -1;
}

void func_80017B74(Piece_2 *pc, PieceModel *model, PlayerState *p) {
    CellPrim_2 *cell;
    BarPrim_2 *bar;
    POLY_FT4 *ft;
    POLY_F4 *f;
    s32 type;
    s32 rot;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    u16 clut;
    u16 flash;
    u8 pal;
    u8 item;
    u8 u;
    u8 v;
    s32 i;
    s32 j;

    if (pc->flags & 0x400) {
        p->unk_6C = 0;
        return;
    }
    cell = model->cells;
    type = pc->flags & 0xF;
    bar = model->bars;
    rot = pc->rot;
    clut = func_80055F1C() % 7 + 0x7E02;
    y0 = pc->y;
    if ((pc->flags & 0xF0) == 0x50) {
        y0 += 14;
    }
    y1 = y0 + 14;
    if (p->unk_6C > 0) {
        if (p->unk_6C < 4) {
            p->unk_6C++;
        } else {
            func_8003F028(0, 0, -1);
            p->unk_6C = -1;
        }
    }
    pal = p->unk_34 * 3;
    if (pc->flags & 0x100) {
        item = D_800721CC[(pc->flags >> 11) - 1];
    } else {
        item = 0;
    }
    flash = (((item >> 1) + (pal + 0x1F8)) << 6) | 9;
    for (i = 0; i < 4; i++) {
        x0 = pc->x;
        if ((pc->flags & 0xF0) == 0x50) {
            x0 -= 28;
            y0 -= 14;
        }
        x1 = x0 + 14;
        for (j = 0; j < 4; j++) {
            if ((pc->flags & 0xF0) == 0x50) {
                x1 += 14;
            }
            if (D_80079E88[type][i][rot][j] != 0) {
                v = 10;
                switch (pc->flags & 0xF0) {
                case 0x10:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 1;
                    u = 10;
                    break;
                case 0x20:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 9;
                    u = 50;
                    break;
                case 0x30:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 10;
                    u = 70;
                    break;
                case 0x40:
                    u = 10;
                    break;
                default:
                    if (p->flags & 0x20000000) {
                        clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 1;
                        u = 10;
                    } else {
                        u = 10;
                        clut = (((item >> 1) + (pal + 0x1F8)) << 6) | (type & 0x3F);
                    }
                    break;
                }
                if (item != 0) {
                    v = (pc->flags >> 11) - 1;
                    u = D_800721A4[v][0] + 10;
                    v = D_800721A4[v][1] + 10;
                }
                cell->v[0].vx = x0;
                cell->v[0].vy = y1;
                cell->v[0].vz = 5;
                cell->v[1].vx = x1;
                cell->v[1].vy = y1;
                cell->v[1].vz = 5;
                cell->v[2].vx = x0;
                cell->v[2].vy = y0;
                cell->v[2].vz = 5;
                cell->v[3].vx = x1;
                cell->v[3].vy = y0;
                cell->v[3].vz = 5;
                ft = &cell->prim[D_80179770];
                if (p->unk_6C > 0) {
                    ft->clut = flash;
                    ft->r0 = ft->g0 = ft->b0 = 0xFF;
                } else {
                    ft->clut = clut;
                    ft->r0 = ft->g0 = ft->b0 = p->unk_3C * 3 + 0x46;
                }
                if (p->flags & 0x10000000) {
                    if (p->unk_88[2] != 0x800) {
                        ft->u0 = u - 1;
                        ft->v0 = v - 1;
                        ft->u1 = u + 7;
                        ft->v1 = v - 1;
                        ft->u2 = u - 1;
                        ft->v2 = v + 7;
                        ft->u3 = u + 7;
                        ft->v3 = v + 7;
                    } else {
                        ft->u0 = u;
                        ft->v0 = v;
                        ft->u1 = u + 8;
                        ft->v1 = v;
                        ft->u2 = u;
                        ft->v2 = v + 8;
                        ft->u3 = u + 8;
                        ft->v3 = v + 8;
                    }
                } else {
                    if (p->unk_88[2] == -0x800) {
                        ft->u0 = u - 1;
                        ft->v0 = v - 1;
                        ft->u1 = u + 7;
                        ft->v1 = v - 1;
                        ft->u2 = u - 1;
                        ft->v2 = v + 7;
                        ft->u3 = u + 7;
                        ft->v3 = v + 7;
                    } else {
                        ft->u0 = u;
                        ft->v0 = v;
                        ft->u1 = u + 8;
                        ft->v1 = v;
                        ft->u2 = u;
                        ft->v2 = v + 8;
                        ft->u3 = u + 8;
                        ft->v3 = v + 8;
                    }
                }
                cell++;
                cell->v[0].vx = x1;
                cell->v[0].vy = y1;
                cell->v[0].vz = -5;
                cell->v[1].vx = x0;
                cell->v[1].vy = y1;
                cell->v[1].vz = -5;
                cell->v[2].vx = x1;
                cell->v[2].vy = y0;
                cell->v[2].vz = -5;
                cell->v[3].vx = x0;
                cell->v[3].vy = y0;
                cell->v[3].vz = -5;
                ft = &cell->prim[D_80179770];
                ft->clut = clut;
                ft->r0 = ft->g0 = ft->b0 = 0x60;
                ft->u0 = u;
                ft->v0 = v;
                ft->u1 = u + 8;
                ft->v1 = v;
                ft->u2 = u;
                ft->v2 = v + 8;
                ft->u3 = u + 8;
                ft->v3 = v + 8;
                cell++;
                bar->v[0].vx = x1;
                bar->v[0].vy = y1;
                bar->v[0].vz = 5;
                bar->v[1].vx = x0;
                bar->v[1].vy = y1;
                bar->v[1].vz = 5;
                bar->v[2].vx = x1;
                bar->v[2].vy = y1;
                bar->v[2].vz = -5;
                bar->v[3].vx = x0;
                bar->v[3].vy = y1;
                bar->v[3].vz = -5;
                f = &bar->prim[D_80179770];
                f->r0 = f->g0 = f->b0 = 0x40;
                bar++;
                bar->v[0].vx = x1;
                bar->v[0].vy = y0;
                bar->v[0].vz = -5;
                bar->v[1].vx = x0;
                bar->v[1].vy = y0;
                bar->v[1].vz = -5;
                bar->v[2].vx = x1;
                bar->v[2].vy = y0;
                bar->v[2].vz = 5;
                bar->v[3].vx = x0;
                bar->v[3].vy = y0;
                bar->v[3].vz = 5;
                f = &bar->prim[D_80179770];
                f->r0 = f->g0 = f->b0 = 8;
                bar++;
                bar->v[0].vx = x0;
                bar->v[0].vy = y1;
                bar->v[0].vz = -5;
                bar->v[1].vx = x0;
                bar->v[1].vy = y1;
                bar->v[1].vz = 5;
                bar->v[2].vx = x0;
                bar->v[2].vy = y0;
                bar->v[2].vz = -5;
                bar->v[3].vx = x0;
                bar->v[3].vy = y0;
                bar->v[3].vz = 5;
                f = &bar->prim[D_80179770];
                f->r0 = f->g0 = f->b0 = 0x10;
                bar++;
                bar->v[0].vx = x1;
                bar->v[0].vy = y1;
                bar->v[0].vz = 5;
                bar->v[1].vx = x1;
                bar->v[1].vy = y1;
                bar->v[1].vz = -5;
                bar->v[2].vx = x1;
                bar->v[2].vy = y0;
                bar->v[2].vz = 5;
                bar->v[3].vx = x1;
                bar->v[3].vy = y0;
                bar->v[3].vz = -5;
                f = &bar->prim[D_80179770];
                f->r0 = f->g0 = f->b0 = 0x20;
                bar++;
            }
            x0 = x1;
            x1 += 14;
        }
        y1 = y0;
        y0 -= 14;
    }
    func_80050BD0(model, D_80179768 + 0x84, D_80179770);
}

void func_800181F4(Piece_2 *pc, PieceModel *model, PlayerState *p) {
    CellPrim_2 *cell;
    BarPrim_2 *bar;
    POLY_FT4 *ft;
    POLY_F4 *f;
    s32 type;
    s32 rot;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    u16 clut;
    u8 pal;
    u8 item;
    u8 u;
    u8 v;
    s32 i;
    s32 j;

    cell = model->cells;
    if (pc->flags & 0x400) {
        return;
    }
    type = pc->flags & 0xF;
    bar = model->bars;
    rot = pc->rot;
    clut = func_80055F1C() % 7 + 0x7E02;
    y0 = pc->y;
    if ((pc->flags & 0xF0) == 0x50) {
        y0 += 14;
    }
    y1 = y0 + 14;
    pal = p->unk_34 * 3;
    if (pc->flags & 0x100) {
        item = D_800721CC[(pc->flags >> 11) - 1];
    } else {
        item = 0;
    }
    for (i = 0; i < 4; i++) {
        x0 = pc->x;
        if ((pc->flags & 0xF0) == 0x50) {
            x0 -= 28;
            y0 -= 14;
        }
        x1 = x0 + 14;
        for (j = 0; j < 4; j++) {
            if ((pc->flags & 0xF0) == 0x50) {
                x1 += 14;
            }
            if (D_80079E88[type][i][rot][j] != 0) {
                v = 10;
                switch (pc->flags & 0xF0) {
                case 0x10:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 1;
                    u = 10;
                    break;
                case 0x20:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 9;
                    u = 50;
                    break;
                case 0x30:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 10;
                    u = 70;
                    break;
                case 0x40:
                    u = 10;
                    break;
                default:
                    u = 10;
                    if (p->flags & 0x20000000) {
                        clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 1;
                    } else {
                        clut = (((item >> 1) + (pal + 0x1F8)) << 6) | (type & 0x3F);
                    }
                    break;
                }
                if (item != 0) {
                    v = (pc->flags >> 11) - 1;
                    u = D_800721A4[v][0] + 10;
                    v = D_800721A4[v][1] + 10;
                }
                cell->v[0].vx = x0;
                cell->v[0].vy = y1;
                cell->v[0].vz = 5;
                cell->v[1].vx = x1;
                cell->v[1].vy = y1;
                cell->v[1].vz = 5;
                cell->v[2].vx = x0;
                cell->v[2].vy = y0;
                cell->v[2].vz = 5;
                cell->v[3].vx = x1;
                cell->v[3].vy = y0;
                cell->v[3].vz = 5;
                ft = &cell->prim[D_80179770];
                ft->clut = clut;
                ft->r0 = ft->g0 = ft->b0 = 0x80;
                if (p->flags & 0x10000000) {
                    if (p->unk_88[2] != 0x800) {
                        ft->u0 = u - 1;
                        ft->v0 = v - 1;
                        ft->u1 = u + 7;
                        ft->v1 = v - 1;
                        ft->u2 = u - 1;
                        ft->v2 = v + 7;
                        ft->u3 = u + 7;
                        ft->v3 = v + 7;
                    } else {
                        ft->u0 = u;
                        ft->v0 = v;
                        ft->u1 = u + 8;
                        ft->v1 = v;
                        ft->u2 = u;
                        ft->v2 = v + 8;
                        ft->u3 = u + 8;
                        ft->v3 = v + 8;
                    }
                } else {
                    if (p->unk_88[2] == -0x800) {
                        ft->u0 = u - 1;
                        ft->v0 = v - 1;
                        ft->u1 = u + 7;
                        ft->v1 = v - 1;
                        ft->u2 = u - 1;
                        ft->v2 = v + 7;
                        ft->u3 = u + 7;
                        ft->v3 = v + 7;
                    } else {
                        ft->u0 = u;
                        ft->v0 = v;
                        ft->u1 = u + 8;
                        ft->v1 = v;
                        ft->u2 = u;
                        ft->v2 = v + 8;
                        ft->u3 = u + 8;
                        ft->v3 = v + 8;
                    }
                }
                cell++;
                cell->v[0].vx = x1;
                cell->v[0].vy = y1;
                cell->v[0].vz = -5;
                cell->v[1].vx = x0;
                cell->v[1].vy = y1;
                cell->v[1].vz = -5;
                cell->v[2].vx = x1;
                cell->v[2].vy = y0;
                cell->v[2].vz = -5;
                cell->v[3].vx = x0;
                cell->v[3].vy = y0;
                cell->v[3].vz = -5;
                ft = &cell->prim[D_80179770];
                ft->clut = clut;
                ft->r0 = ft->g0 = ft->b0 = 0x60;
                ft->u0 = u;
                ft->v0 = v;
                ft->u1 = u + 8;
                ft->v1 = v;
                ft->u2 = u;
                ft->v2 = v + 8;
                ft->u3 = u + 8;
                ft->v3 = v + 8;
                cell++;
                bar->v[0].vx = x1;
                bar->v[0].vy = y1;
                bar->v[0].vz = 5;
                bar->v[1].vx = x0;
                bar->v[1].vy = y1;
                bar->v[1].vz = 5;
                bar->v[2].vx = x1;
                bar->v[2].vy = y1;
                bar->v[2].vz = -5;
                bar->v[3].vx = x0;
                bar->v[3].vy = y1;
                bar->v[3].vz = -5;
                f = &bar->prim[D_80179770];
                f->r0 = f->g0 = f->b0 = 0x40;
                bar++;
                bar->v[0].vx = x1;
                bar->v[0].vy = y0;
                bar->v[0].vz = -5;
                bar->v[1].vx = x0;
                bar->v[1].vy = y0;
                bar->v[1].vz = -5;
                bar->v[2].vx = x1;
                bar->v[2].vy = y0;
                bar->v[2].vz = 5;
                bar->v[3].vx = x0;
                bar->v[3].vy = y0;
                bar->v[3].vz = 5;
                f = &bar->prim[D_80179770];
                f->r0 = f->g0 = f->b0 = 8;
                bar++;
                bar->v[0].vx = x0;
                bar->v[0].vy = y1;
                bar->v[0].vz = -5;
                bar->v[1].vx = x0;
                bar->v[1].vy = y1;
                bar->v[1].vz = 5;
                bar->v[2].vx = x0;
                bar->v[2].vy = y0;
                bar->v[2].vz = -5;
                bar->v[3].vx = x0;
                bar->v[3].vy = y0;
                bar->v[3].vz = 5;
                f = &bar->prim[D_80179770];
                f->r0 = f->g0 = f->b0 = 0x10;
                bar++;
                bar->v[0].vx = x1;
                bar->v[0].vy = y1;
                bar->v[0].vz = 5;
                bar->v[1].vx = x1;
                bar->v[1].vy = y1;
                bar->v[1].vz = -5;
                bar->v[2].vx = x1;
                bar->v[2].vy = y0;
                bar->v[2].vz = 5;
                bar->v[3].vx = x1;
                bar->v[3].vy = y0;
                bar->v[3].vz = -5;
                f = &bar->prim[D_80179770];
                f->r0 = f->g0 = f->b0 = 0x20;
                bar++;
            }
            x0 = x1;
            x1 += 14;
        }
        y1 = y0;
        y0 -= 14;
    }
    func_80050BD0(model, D_80179768 + 0x80, D_80179770);
}

void func_80018808(Piece_2 *pc, PieceModel *model, PlayerState *p) {
    CellPrim_2 *cell;
    BarPrim_2 *bar;
    POLY_FT4 *ft;
    POLY_F4 *f;
    s32 type;
    s32 rot;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    u16 clut;
    u8 pal;
    u8 item;
    u8 u;
    u8 v;
    s32 i;
    s32 j;

    cell = model->cells;
    if (pc->flags & 0x400) {
        return;
    }
    type = pc->flags & 0xF;
    bar = model->bars;
    rot = pc->rot;
    clut = func_80055F1C() % 7 + 0x7E02;
    y0 = pc->y;
    if ((pc->flags & 0xF0) == 0x50) {
        y0 += 14;
    }
    y1 = y0 + 14;
    pal = p->unk_34 * 3;
    if (pc->flags & 0x100) {
        item = D_800721CC[(pc->flags >> 11) - 1];
    } else {
        item = 0;
    }
    for (i = 0; i < 4; i++) {
        x0 = pc->x;
        if ((pc->flags & 0xF0) == 0x50) {
            x0 -= 28;
            y0 -= 14;
        }
        x1 = x0 + 14;
        for (j = 0; j < 4; j++) {
            if ((pc->flags & 0xF0) == 0x50) {
                x1 += 14;
            }
            if (D_80079E88[type][i][rot][j] != 0) {
                v = 10;
                switch (pc->flags & 0xF0) {
                case 0x10:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 1;
                    u = 10;
                    break;
                case 0x20:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 9;
                    u = 50;
                    break;
                case 0x30:
                    clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 10;
                    u = 70;
                    break;
                case 0x40:
                    u = 10;
                    break;
                default:
                    if (p->flags & 0x20000000) {
                        u = 10;
                        clut = (((item >> 1) + (pal + 0x1F8)) << 6) + 1;
                    } else {
                        u = 10;
                        clut = (((item >> 1) + (pal + 0x1F8)) << 6) | (type & 0x3F);
                    }
                    break;
                }
                if (item != 0) {
                    v = (pc->flags >> 11) - 1;
                    u = D_800721A4[v][0] + 10;
                    v = D_800721A4[v][1] + 10;
                }
                cell->v[0].vx = x0;
                cell->v[0].vy = y1;
                cell->v[0].vz = 5;
                cell->v[1].vx = x1;
                cell->v[1].vy = y1;
                cell->v[1].vz = 5;
                cell->v[2].vx = x0;
                cell->v[2].vy = y0;
                cell->v[2].vz = 5;
                cell->v[3].vx = x1;
                cell->v[3].vy = y0;
                cell->v[3].vz = 5;
                ft = &cell->prim[D_80179770];
                ft->clut = clut;
                ft->r0 = ft->g0 = ft->b0 = 0x2A;
                if (p->flags & 0x10000000) {
                    ft->u0 = u - 1;
                    ft->v0 = v - 1;
                    ft->u1 = u + 7;
                    ft->v1 = v - 1;
                    ft->u2 = u - 1;
                    ft->v2 = v + 7;
                    ft->u3 = u + 7;
                    ft->v3 = v + 7;
                } else {
                    ft->u0 = u;
                    ft->v0 = v;
                    ft->u1 = u + 8;
                    ft->v1 = v;
                    ft->u2 = u;
                    ft->v2 = v + 8;
                    ft->u3 = u + 8;
                    ft->v3 = v + 8;
                }
                cell++;
                cell->v[0].vx = x1;
                cell->v[0].vy = y1;
                cell->v[0].vz = -5;
                cell->v[1].vx = x0;
                cell->v[1].vy = y1;
                cell->v[1].vz = -5;
                cell->v[2].vx = x1;
                cell->v[2].vy = y0;
                cell->v[2].vz = -5;
                cell->v[3].vx = x0;
                cell->v[3].vy = y0;
                cell->v[3].vz = -5;
                ft = &cell->prim[D_80179770];
                ft->clut = clut;
                ft->r0 = ft->g0 = ft->b0 = 0x20;
                ft->u0 = u;
                ft->v0 = v;
                ft->u1 = u + 8;
                ft->v1 = v;
                ft->u2 = u;
                ft->v2 = v + 8;
                ft->u3 = u + 8;
                ft->v3 = v + 8;
                cell++;
                bar->v[0].vx = x1;
                bar->v[0].vy = y1;
                bar->v[0].vz = 5;
                bar->v[1].vx = x0;
                bar->v[1].vy = y1;
                bar->v[1].vz = 5;
                bar->v[2].vx = x1;
                bar->v[2].vy = y1;
                bar->v[2].vz = -5;
                bar->v[3].vx = x0;
                bar->v[3].vy = y1;
                bar->v[3].vz = -5;
                f = &bar->prim[D_80179770];
                f->r0 = f->g0 = f->b0 = 0x10;
                bar++;
                bar->v[0].vx = x1;
                bar->v[0].vy = y0;
                bar->v[0].vz = -5;
                bar->v[1].vx = x0;
                bar->v[1].vy = y0;
                bar->v[1].vz = -5;
                bar->v[2].vx = x1;
                bar->v[2].vy = y0;
                bar->v[2].vz = 5;
                bar->v[3].vx = x0;
                bar->v[3].vy = y0;
                bar->v[3].vz = 5;
                f = &bar->prim[D_80179770];
                f->r0 = f->g0 = f->b0 = 2;
                bar++;
                bar->v[0].vx = x0;
                bar->v[0].vy = y1;
                bar->v[0].vz = -5;
                bar->v[1].vx = x0;
                bar->v[1].vy = y1;
                bar->v[1].vz = 5;
                bar->v[2].vx = x0;
                bar->v[2].vy = y0;
                bar->v[2].vz = -5;
                bar->v[3].vx = x0;
                bar->v[3].vy = y0;
                bar->v[3].vz = 5;
                f = &bar->prim[D_80179770];
                f->r0 = f->g0 = f->b0 = 5;
                bar++;
                bar->v[0].vx = x1;
                bar->v[0].vy = y1;
                bar->v[0].vz = 5;
                bar->v[1].vx = x1;
                bar->v[1].vy = y1;
                bar->v[1].vz = -5;
                bar->v[2].vx = x1;
                bar->v[2].vy = y0;
                bar->v[2].vz = 5;
                bar->v[3].vx = x1;
                bar->v[3].vy = y0;
                bar->v[3].vz = -5;
                f = &bar->prim[D_80179770];
                f->r0 = f->g0 = f->b0 = 10;
                bar++;
            }
            x0 = x1;
            x1 += 14;
        }
        y1 = y0;
        y0 -= 14;
    }
    func_80050BD0(model, D_80179768 + 0x84, D_80179770);
}

void func_80018DD8(PlayerState *p, Unk18DD8 *out) {
    s32 col = p->x.w.hi - 6;
    s32 row = p->y.w.hi;

    out->x = col * 14;
    out->y = row * 14;
    out->unk_4 = p->unk_9C;
    out->unk_6 = p->unk_9E;
    func_80060C3C(p);
    func_80060CCC(p);
}

void func_80018E4C(PlayerState *obj, Vec *v) {
    v->x = -28;
    v->y = 336;
    v->z = obj->unk_9A;
    v->pad = 0;
    func_80060C3C();
    func_80060CCC(obj);
}

void func_80018E98(PlayerState *p, RECT *r) {
    s32 y = p->y.w.hi;
    s32 i = y;
    s32 x = (p->x.w.hi - 6) * 14;

    while (i > 0) {
        if (func_80018F7C(p, p->x.w.hi, y - 1, p->unk_9E) != 0) {
            i = 0;
        } else {
            y = y - 1;
        }
        i--;
    }
    y *= 14;
    r->x = x;
    r->y = y;
    r->w = p->unk_9C;
    r->h = p->unk_9E;
    func_80060C3C(p);
    func_80060CCC(p);
}

s32 func_80018F7C(PlayerState *p, s16 x, s16 y, s16 rot) {
    s16 type;
    s32 i;
    s32 j;

    type = p->unk_9C & 0xF;
    if ((p->unk_9C & 0xF0) == 0x50) {
        x -= 2;
        y++;
        for (i = 0; i < 8; i++) {
            if (y - i < 22) {
                for (j = 0; j < 8; j++) {
                    if (D_80079E88[type][i / 2][rot][j / 2] != 0 && p->field[y - i][x + j] != 0) {
                        return 1;
                    }
                }
            }
        }
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (y - i < 22) {
            for (j = 0; j < 4; j++) {
                if (D_80079E88[type][i][rot][j] != 0 && p->field[y - i][x + j] != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 func_8001910C(PlayerState *p, s16 x, s16 y, s16 rot) {
    s16 type;
    s32 i;
    s32 j;
    s32 k;

    type = p->unk_9C & 0xF;
    if ((p->unk_9C & 0xF0) == 0x50) {
        x -= 2;
        y++;
        for (i = 0; i < 8; i++) {
            if (y - i < 22) {
                for (j = 0; j < 8; j++) {
                    if (D_80079E88[type][i / 2][rot][j / 2] != 0 && p->field[y - i][x + j] != 0) {
                        if (type != 2 && j != 2 && j != 3) {
                            for (k = 1; k < 2; k++) {
                                if (func_80018F7C(p, x + k * 2 + 2, y - 1, rot) == 0) {
                                    p->x.w.hi += k * 2;
                                    return 0;
                                }
                            }
                            for (k = 1; k < 2; k++) {
                                if (func_80018F7C(p, x - k * 2 + 2, y - 1, rot) == 0) {
                                    p->x.w.hi -= k * 2;
                                    return 0;
                                }
                            }
                        }
                        return 1;
                    }
                }
            }
        }
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (y - i < 22) {
            for (j = 0; j < 4; j++) {
                if ((u32)(x + j) < 12 && D_80079E88[type][i][rot][j] != 0 && p->field[y - i][x + j] != 0) {
                    if (type != 2 && j != 1) {
                        for (k = 1; k < 2; k++) {
                            if (func_80018F7C(p, x + k, y, rot) == 0) {
                                p->x.w.hi += k;
                                return 0;
                            }
                        }
                        for (k = 1; k < 2; k++) {
                            if (func_80018F7C(p, x - k, y, rot) == 0) {
                                p->x.w.hi -= k;
                                return 0;
                            }
                        }
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

void func_80019470(PlayerState *p) {
    s32 type;
    s16 x;
    s32 rot;
    s16 y;
    s32 i;
    s32 j;
    u32 tmp;

    if (p->unk_9C & 0x400) {
        return;
    }
    type = p->unk_9C & 0xF;
    x = p->x.w.hi;
    rot = (s16)p->unk_9E;
    y = p->y.w.hi;
    i = 0;
    if ((p->unk_9C & 0xF0) == 0x50) {
        x -= 2;
        y += 1;
        for (; i < 8; i++) {
            if (y - i < 22) {
                for (j = 0; j < 8; j++) {
                    if (D_80079E88[type][i / 2][rot][j / 2] != 0) {
                        p->field[y - i][x + j] = p->unk_9C;
                        if (p->unk_9C & 0x100) {
                            p->field[y - i][x + j] |= 0x100;
                            tmp = p->unk_9C;
                            p->field[y - i][x + j] |= tmp & 0xF800;
                        }
                    }
                }
            }
        }
    } else {
        for (; i < 4; i++) {
            if (y - i < 22) {
                for (j = 0; j < 4; j++) {
                    if (D_80079E88[type][i][rot][j] != 0) {
                        p->field[y - i][x + j] = p->unk_9C;
                        if (p->unk_9C & 0x100) {
                            p->field[y - i][x + j] |= 0x100;
                            tmp = p->unk_9C;
                            p->field[y - i][x + j] |= tmp & 0xF800;
                        }
                    }
                }
            }
        }
    }
    p->unk_9C |= 0x400;
}

s32 func_8001965C(RepeatState *s, s32 pad) {
    s32 result = 0;

    if (D_801C2128[pad] & 0x2000) {
        if (D_801C2120[pad] & 0x2000) {
            s->repeat = 0;
            result = 0x2000;
        } else if (s->repeat < 14) {
            s->repeat++;
        } else {
            result = 0x2000;
        }
    }
    if (D_801C2128[pad] & 0x8000) {
        if (D_801C2120[pad] & 0x8000) {
            s->repeat = 0;
            result = 0x8000;
        } else if (s->repeat < 14) {
            s->repeat++;
        } else {
            result = 0x8000;
        }
    }
    return result;
}

void func_80019740(PlayerState *p) {
    s32 type;
    s16 x;
    s32 rot;
    s16 y;
    s32 i;
    s32 j;
    BlockObj *o;

    if ((u16)p->unk_9C >> 11) {
        func_80048ECC(p->unk_34);
    }
    func_8003F028(0, 2, -1);
    type = p->unk_9C & 0xF;
    x = p->x.w.hi;
    rot = (s16)p->unk_9E;
    y = p->y.w.hi;
    i = 0;
    if ((p->unk_9C & 0xF0) == 0x50) {
        x -= 2;
        y += 1;
        for (; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                if (D_80079E88[type][i][rot][j] != 0) {
                    o = (BlockObj *)func_8004FDF4();
                    if (o != NULL) {
                        o->active = 1;
                        o->type = 0;
                        o->arg = 1;
                        o->y = y - i * 2;
                        o->x = x + j * 2;
                        o->kind = type;
                        o->owner = p;
                    }
                }
            }
        }
    } else {
        for (; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                if (D_80079E88[type][i][rot][j] != 0) {
                    o = (BlockObj *)func_8004FDF4();
                    if (o != NULL) {
                        o->active = 1;
                        o->y = y - i;
                        o->type = 0;
                        o->arg = 0;
                        o->x = x + j;
                        o->kind = type;
                        o->owner = p;
                    }
                }
            }
        }
    }
    p->unk_9C &= ~0x50;
    p->unk_9C |= 0x400;
}

void func_80019938(MATRIX *arg0, s32 arg1, s32 arg2, s32 arg3) {
    MATRIX m;
    CubeModel model;
    CubeFace *f;
    POLY_F4 *p;
    u8 r, g, b;
    s32 i, j;
    Fixed x, y;
    s32 z;
    s32 dx, dy;
    s32 ang;
    s32 t;

    arg3 &= 0xF;
    r = D_8007A0C8[arg3][0] * 3 / 4 + 0x40;
    g = D_8007A0C8[arg3][1] * 3 / 4 + 0x40;
    b = D_8007A0C8[arg3][2] * 3 / 4 + 0x40;

    model.count = 6;
    model.unk02 = 0x28;

    f = &model.face[0];
    f->v[0].vx = -7;
    f->v[0].vy = 7;
    f->v[0].vz = 5;
    f->v[1].vx = 7;
    f->v[1].vy = 7;
    f->v[1].vz = 5;
    f->v[2].vx = -7;
    f->v[2].vy = -7;
    f->v[2].vz = 5;
    f->v[3].vx = 7;
    f->v[3].vy = -7;
    f->v[3].vz = 5;
    f->poly[0].r0 = r;
    f->poly[0].g0 = g;
    f->poly[0].b0 = b;

    f = &model.face[1];
    f->v[0].vx = 7;
    f->v[0].vy = 7;
    f->v[0].vz = -5;
    f->v[1].vx = -7;
    f->v[1].vy = 7;
    f->v[1].vz = -5;
    f->v[2].vx = 7;
    f->v[2].vy = -7;
    f->v[2].vz = -5;
    f->v[3].vx = -7;
    f->v[3].vy = -7;
    f->v[3].vz = -5;
    f->poly[0].r0 = r * 75 / 100;
    f->poly[0].g0 = g * 75 / 100;
    f->poly[0].b0 = b * 75 / 100;

    f = &model.face[2];
    f->v[0].vx = 7;
    f->v[0].vy = 7;
    f->v[0].vz = 5;
    f->v[1].vx = -7;
    f->v[1].vy = 7;
    f->v[1].vz = 5;
    f->v[2].vx = 7;
    f->v[2].vy = 7;
    f->v[2].vz = -5;
    f->v[3].vx = -7;
    f->v[3].vy = 7;
    f->v[3].vz = -5;
    f->poly[0].r0 = r * 85 / 100;
    f->poly[0].g0 = g * 85 / 100;
    f->poly[0].b0 = b * 85 / 100;

    f = &model.face[3];
    f->v[0].vx = 7;
    f->v[0].vy = -7;
    f->v[0].vz = -5;
    f->v[1].vx = -7;
    f->v[1].vy = -7;
    f->v[1].vz = -5;
    f->v[2].vx = 7;
    f->v[2].vy = -7;
    f->v[2].vz = 5;
    f->v[3].vx = -7;
    f->v[3].vy = -7;
    f->v[3].vz = 5;
    f->poly[0].r0 = r * 30 / 100;
    f->poly[0].g0 = g * 30 / 100;
    f->poly[0].b0 = b * 30 / 100;

    f = &model.face[4];
    f->v[0].vx = -7;
    f->v[0].vy = 7;
    f->v[0].vz = -5;
    f->v[1].vx = -7;
    f->v[1].vy = 7;
    f->v[1].vz = 5;
    f->v[2].vx = -7;
    f->v[2].vy = -7;
    f->v[2].vz = -5;
    f->v[3].vx = -7;
    f->v[3].vy = -7;
    f->v[3].vz = 5;
    f->poly[0].r0 = r * 40 / 100;
    f->poly[0].g0 = g * 40 / 100;
    f->poly[0].b0 = b * 40 / 100;

    f = &model.face[5];
    f->v[0].vx = 7;
    f->v[0].vy = 7;
    f->v[0].vz = 5;
    f->v[1].vx = 7;
    f->v[1].vy = 7;
    f->v[1].vz = -5;
    f->v[2].vx = 7;
    f->v[2].vy = -7;
    f->v[2].vz = 5;
    f->v[3].vx = 7;
    f->v[3].vy = -7;
    f->v[3].vz = -5;
    f->poly[0].r0 = r * 60 / 100;
    f->poly[0].g0 = g * 60 / 100;
    f->poly[0].b0 = b * 60 / 100;

    f = model.face;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 2; j++) {
            func_800588BC(&f->poly[j]);
            func_8005881C(&f->poly[j], 0);
        }
        f->poly[1].r0 = f->poly[0].r0;
        f->poly[1].g0 = f->poly[0].g0;
        f->poly[1].b0 = f->poly[0].b0;
        f++;
    }
    f->poly[0].tag = -1;

    x.w.lo = 0;
    x.w.hi = (arg2 - 6) * 14 + 7;
    y.w.lo = 0;
    y.w.hi = arg1 * 14 + 7;
    i = (arg2 - 6) * 160;
    dx = func_8005FA5C(i) * 12;
    i = func_8005FB2C(i) * 40;
    t = func_80055F1C();
    z = 0;
    dy = (22 - arg1) * 0x3800 + t % 0x1200;
    dx += (22 - arg1) * dx / 22;
    m = *arg0;
    ang = 0;
    while (y.w.hi >= -83) {
        func_80031010(&m);
        func_80031210(x.w.hi, y.w.hi, z >> 16);
        func_800313D8(ang, 0x78);
        ang -= 500;
        x.l += dx;
        y.l += dy;
        z += i;
        func_80060C3C(D_801C1218);
        dy -= 0x6000;
        func_80060CCC(D_801C1218);
        func_80050BD0(&model, D_80179768 + 0x80, D_80179770);
        func_8005186C();
    }
    func_8005186C();
    func_80051854();
}

void func_80019FD0(PlayerState *p) {
    s32 i;
    s32 j;

    for (i = 1; i < 21; i++) {
        for (j = 1; j < 11; j++) {
            p->field[i][j] &= ~0x100;
        }
    }
    p->unk_9A &= ~0x100;
    func_80048ECC(p->unk_34);
}

s32 func_8001A040(BoardState *arg0) {
    s32 i;
    s32 j;

    for (i = 1; i < 21; i++) {
        for (j = 1; j < 11; j++) {
            if (arg0->board[i][j] != 0) {
                return 0;
            }
        }
    }
    return 1;
}

void func_8001A08C(SPRT_16 *sprt) {
    s32 i;

    for (i = 0; i < 800; i++, sprt++) {
        SetLineF2(sprt);
        sprt->r0 = 0x80;
        sprt->g0 = 0x80;
        sprt->b0 = 0x80;
    }
}

void func_8001A0FC(void) {
    s32 i;
    s32 j;
    SPRT_16 *sp;

    for (i = 0; i < 2; i++) {
        D_80176938[i].unk_34 = i;
        func_80015DF8(&D_80176938[i], &D_800E8370[i], &D_800F3F00[i]);
        sp = (*(SPRT_16 (*)[2][800])&D_80124B70)[i];
        for (j = 0; j < 800; j++, sp++) {
            SetLineF2(sp);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
        }
        func_80017A24(&D_80120FF0[i]);
        func_80017A24(&D_80122310[i]);
        func_80017A24(&D_80123630[i]);
    }
}
