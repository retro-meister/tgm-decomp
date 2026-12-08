#include "game.h"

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

void func_80016084(PlayerState *p, PlayerBufA *a, PlayerBufB *b, SPRT_16 *sp);
void func_80017B74(Piece *pc, Panel *panel, PlayerState *p);
void func_800181F4(Piece *pc, Panel *panel, PlayerState *p);
void func_80018808(Piece *pc, Panel *panel, PlayerState *p);
void func_80018DD8(PlayerState *p, Piece *pc);
void func_80018E4C(PlayerState *p, Piece *pc);
void func_80018E98(PlayerState *p, Piece *pc);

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
