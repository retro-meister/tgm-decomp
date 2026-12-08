#include "game.h"

typedef struct {
    u16 active;
    u16 x;
    u16 y;
} PanelPos;

extern PanelPos D_800723FC[2][2][4];
extern s32 D_8006E508[];
extern char D_8006E510[];
extern u8 D_80172310;

void func_80028518(u16 x, u16 y, char *str, PlayerState *p);
void func_80028688(u16 x, u16 y, char *str, PlayerState *p);
char *func_800295B8(u32 time);
void func_80029BD4(u8 arg0, s32 arg1);

void func_80028F10(u8 arg0) {
    char buf1[64];
    char buf2[64];
    PlayerState *p1;
    PlayerState *p2;
    PanelPos *pos1;
    PanelPos *pos2;
    s32 i;
    u16 x;

    pos1 = D_800723FC[arg0][0];
    pos2 = D_800723FC[arg0][1];
    p1 = &D_80176938[0];
    p2 = &D_80176938[1];
    if (arg0 == 0 && (D_801C1208 & 0x400)) {
        p1 = p2;
        pos1 = D_800723FC[0][1];
    }
    if (D_80172310 != 0) {
        func_80029BD4(arg0, ((u32)D_801C1208 >> 12) & 1);
    }
    for (i = 0; i < 4; i++, pos1++, pos2++) {
        switch (i) {
        case 0:
            if (p1->grade >= 17) {
                memcpy(buf1, D_8006E508, 7);
            } else {
                sprintf(buf1, D_8006E510, p1->unk_70);
            }
            if (p2->grade >= 17) {
                memcpy(buf2, D_8006E508, 7);
            } else {
                sprintf(buf2, D_8006E510, p2->unk_70);
            }
            break;
        case 1:
            sprintf(buf1, D_8006E510, (u16)p1->unk_60);
            sprintf(buf2, D_8006E510, (u16)p2->unk_60);
            break;
        case 2:
            sprintf(buf1, D_8006E510, p1->score);
            sprintf(buf2, D_8006E510, p2->score);
            break;
        case 3:
            strcpy(buf1, func_800295B8(p1->unk_54));
            strcpy(buf2, func_800295B8(p2->unk_54));
            break;
        }
        if (pos1->active != 0) {
            if (i == 3) {
                if (p1->flags & 0x10000000) {
                    func_80028688(pos1->x, pos1->y - 0xBB, buf1, p1);
                } else {
                    func_80028688(pos1->x, pos1->y + 0xA, buf1, p1);
                }
            } else {
                if (arg0 == 0 && (D_801C1208 & 0x200)) {
                    x = pos1->x;
                    x -= strlen(buf1) * 8;
                    func_80028518(x, pos1->y + 0xA, buf1, p1);
                } else {
                    func_80028518(pos1->x, pos1->y + 0xA, buf1, p1);
                }
            }
        }
        if (arg0 != 0 && pos2->active != 0) {
            if (i == 3) {
                if (p2->flags & 0x10000000) {
                    func_80028688(pos2->x, pos2->y - 0xBB, buf2, p2);
                } else {
                    func_80028688(pos2->x, pos2->y + 0xA, buf2, p2);
                }
            } else {
                x = pos2->x;
                x -= strlen(buf2) * 8;
                func_80028518(x, pos2->y + 0xA, buf2, p2);
            }
        }
    }
}
