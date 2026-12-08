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
    u16 active;
    s16 x;
    s16 y;
} PanelPos;

extern Panel D_8012B058[2];
extern PanelPos D_8007248C[2];
extern PanelPos D_800724A4[2];
extern char D_8006E510[];
extern u8 *D_80179768;

void func_8005018C(u8 *ot, void *prim);
void func_80028518(u16 x, u16 y, char *str, PlayerState *p);

void func_800292E4(u8 arg0) {
    char buf[8];
    s16 i;
    s16 x;
    s16 w;
    u8 *ot;
    SPRT *s;
    PanelPos *pos;
    PanelPos *pos2;
    PlayerState *p;
    PlayerState *p2;

    ot = D_80179768 + 0x190;
    p = &D_80176938[0];
    p2 = &D_80176938[1];
    if (arg0 == 0) {
        for (i = 0; i < 2; i++) {
            p = &D_80176938[i];
            pos = &D_8007248C[i];
            if (p->unk_35 != 0) {
                break;
            }
        }
        if (i < 2) {
            s = &D_8012B058[D_80179770].d[0];
            s->x0 = pos->x;
            s->y0 = pos->y;
            func_8005018C(ot, s);
            sprintf(buf, D_8006E510, p->unk_35);
            if (i == 0) {
                w = strlen(buf) * 8 + 1;
                x = pos->x - w;
            } else {
                x = pos->x + s->w + 2;
            }
            func_80028518(x, pos->y + 6, buf, p);
        }
    } else {
        pos = &D_800724A4[0];
        sprintf(buf, D_8006E510, 2);
        pos2 = &D_800724A4[1];
        if (p->unk_35 != 0) {
            s = &D_8012B058[D_80179770].d[0];
            s->x0 = pos->x;
            s->y0 = pos->y;
            func_8005018C(ot, s);
            sprintf(buf, D_8006E510, p->unk_35);
            x = pos->x + s->w + 2;
            func_80028518(x, pos->y + 6, buf, p);
        }
        if (p2->unk_35 != 0) {
            s = &D_8012B058[D_80179770].d[1];
            s->x0 = pos2->x;
            s->y0 = pos2->y;
            func_8005018C(ot, s);
            sprintf(buf, D_8006E510, p2->unk_35);
            w = strlen(buf) * 8 + 1;
            x = pos2->x - w;
            func_80028518(x, pos2->y + 6, buf, p2);
        }
    }
}
