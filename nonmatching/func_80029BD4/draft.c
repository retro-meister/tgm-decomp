#include "game.h"

typedef struct {
    SPRT a[10];
    SPRT b[10];
    SPRT c;
    SPRT d[2];
    DR_TPAGE tpage0;
    DR_TPAGE tpage1;
    DR_TPAGE tpage2;
} Panel;

typedef struct {
    s16 unk_00;
    s16 x;
    s16 y;
} PanelPos;

typedef struct {
    s32 unk_00;
    u8 pad_04[0x08];
    u8 unk_0C;
    u8 pad_0D[0x03];
    u8 unk_10;
    u8 pad_11[0x03];
    s32 unk_14;
} SceneState;

extern Panel D_8012B058[2];
extern PanelPos D_800724B0[][2];
extern SceneState D_80172300;
extern char D_8006E510[];

void func_80028518(u16 x, u16 y, char *str, PlayerState *ps);
void func_80028688(u16 x, u16 y, char *str, PlayerState *ps);

void func_80029BD4(u8 mode, s32 alt) {
    char buf[8];
    PanelPos *pos;
    SPRT *s;
    s32 i;

    if (mode == 0) {
        alt = (D_801C1208 & 0x400) > 0;
    }
    pos = &D_800724B0[mode][alt];
    for (i = 0; i < 2; i++) {
        s = &D_8012B058[i].c;
        s->x0 = pos->x;
        s->y0 = pos->y;
        if (D_80172300.unk_10 >= 2) {
            s->u0 = 0x50;
        } else {
            s->u0 = 0x28;
        }
        s->v0 = 0x44;
    }
    sprintf(buf, D_8006E510, D_80172300.unk_10);
    if (mode != 0) {
        func_80028518(pos->x - 3 - strlen(buf) * 8, pos->y - 3, buf, NULL);
    } else {
        func_80028688(pos->x - 3 - strlen(buf) * 10, pos->y - 7, buf, NULL);
    }
}
