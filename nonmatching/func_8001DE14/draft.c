#include "game.h"
#include "gtemac.h"

typedef struct {
    unsigned addr : 24;
    unsigned len : 8;
} P_TAG;

#define setaddr(p, _addr) (((P_TAG *)(p))->addr = (u32)(_addr))
#define getaddr(p) (u32)(((P_TAG *)(p))->addr)
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)

typedef struct {
    char text[6];
} Label;

extern Label D_8006E1BC;
extern Label D_8006E1C4;
extern Label D_8006E1CC;
extern char D_8006E1D4[];
extern char D_8006E1D8[];
extern char D_801711F8[];
extern u16 D_801C1210[2];
extern SVECTOR *D_80185BC8;
extern u32 *D_80179768;

void func_8001E700(TILE *tiles, s32 x, s32 y, s32 w, s32 h, s16 z);
void func_8004AD28(s32 x, s32 y, char *str, u8 color);
void func_8004FBB8(char *buf, s32 x, s32 len);
char *func_80055F5C(char *dst, char *src);
void func_80060C3C(PlayerState *p);
void func_80060CCC(PlayerState *p);
void func_80051890(s32 arg0);

void func_8001DE14(s16 *done) {
    TILE box[2];
    TILE cursor[2];
    u8 sel;
    u8 who;
    u16 edit;
    u16 held;
    PlayerState *p;
    TILE *t;
    u8 row;
    u8 col;
    u8 mode;
    u16 trg;
    u16 rep;
    s32 i;
    s32 x;
    s32 y;
    s32 cur;
    s32 c;
    s32 hl;
    u8 color;
    char *buf;

    for (cur = 0; cur < 2; cur++) {
        SetLineF2(&cursor[cur]);
        c = 0x96 + cur * 0x69;
        cursor[cur].r0 = c;
        cursor[cur].g0 = c;
        cursor[cur].b0 = 0xFF;
    }
    col = 1;
    row = 1;
    sel = 0;
    who = 0;
    edit = 0;
    while (D_801C1208 & 2) {
        func_8005186C();
        if ((D_801C2120[0] | D_801C2120[1]) & 0x100) {
            p->field[row][col] = held;
            who = 1 - who;
            held = ((PlayerState *)p->other)->field[row][col];
        }
        trg = D_801C2128[0] | D_801C2128[1];
        mode = (trg >> 3) & 1;
        p = &D_80176938[who];
        if (trg & 2) {
            mode = 2;
        }
        if (trg & 0x10) {
            mode = 3;
        }
        if (mode != 3) {
            p->field[row][col] = held;
        }
        rep = D_801C1210[0] | D_801C1210[1];
        if (mode != 0) {
            if (rep & 0x1000) {
                sel += 2;
            }
            if (rep & 0x4000) {
                sel += 1;
            }
            sel %= 3;
            switch (mode) {
            case 1:
                x = p->unk_9A;
                break;
            case 2:
                x = p->unk_9C;
                break;
            default:
                x = edit;
                break;
            }
            y = x;
            switch (sel) {
            case 0:
                y &= 0xF;
                if (rep & 0x2000) {
                    y++;
                }
                if (rep & 0x8000) {
                    y--;
                }
                if (y < 0) {
                    y = 8;
                }
                if (y == 9) {
                    y = 0;
                }
                x = (x & ~0xF) | y;
                break;
            case 1:
                y &= 0xF0;
                if (rep & 0x2000) {
                    y += 0x10;
                }
                if (rep & 0x8000) {
                    y -= 0x10;
                }
                if (y < 0) {
                    y = 0x60;
                }
                if (y == 0x70) {
                    y = 0;
                }
                x = (x & ~0xF0) | y;
                break;
            case 2:
                if (rep & 0xA000) {
                    x ^= 0x100;
                }
                break;
            }
            switch (mode) {
            case 1:
                p->unk_9A = x;
                break;
            case 2:
                p->unk_9C = x;
                break;
            default:
                edit = x;
                break;
            }
        } else {
            if ((rep & 0x1000) && row < 20) {
                row++;
            }
            if ((rep & 0x4000) && row >= 2) {
                row--;
            }
            if ((rep & 0x8000) && col >= 2) {
                col--;
            }
            if ((rep & 0x2000) && col < 10) {
                col++;
            }
            if ((D_801C2128[0] | D_801C2128[1]) & 0x20) {
                p->field[row][col] = edit;
            }
            if ((D_801C2128[0] | D_801C2128[1]) & 0x80) {
                p->field[row][col] = 0;
            }
        }
        if (mode == 3) {
            p->field[row][col] = edit;
        } else {
            held = p->field[row][col];
        }
        func_80060C3C(p);
        func_80060CCC(p);
        switch (mode) {
        case 1:
            x = 5;
            y = 22;
            break;
        case 2:
            x = p->x.w.hi + 1;
            y = p->y.w.hi - 2;
            break;
        default:
            x = col;
            y = row;
            break;
        }
        if (mode != 3) {
            D_80185BC8->vz = 5;
            D_80185BC8->vy = y * 14 + 7;
            D_80185BC8->vx = (x - 6) * 14 + 7;
            t = &cursor[D_80179770];
            gte_ldv0(D_80185BC8);
            gte_rtps();
            gte_stsxy(&t->x0);
            if (D_801C1208 & 0x100) {
                t->w = 0xA0;
            } else if (D_801C1208 & 8) {
                t->w = 0xA0;
            } else {
                t->w = 0x3C;
            }
            if (who) {
                t->w += 0x22;
            } else {
                t->w -= 0x22;
            }
            t->h = 0x8E;
            addPrim(&D_80179768[0x21], t);
        }
        switch (mode) {
        case 1:
            cur = p->unk_9A;
            break;
        case 2:
            cur = p->unk_9C;
            break;
        case 3:
            cur = edit;
            break;
        default:
            cur = p->field[row][col];
            break;
        }
        if (D_801C1208 & 0x100) {
            x = 0xA0;
        } else {
            x = 0x3C;
            if (D_801C1208 & 8) {
                x = 0xA0;
            }
        }
        x -= 0x1E;
        y = 0x90;
        for (i = 0, buf = D_801711F8, hl = (mode != 0) * 2; i < 3; i++) {
            switch (i) {
            case 0:
                *(Label *)D_801711F8 = D_8006E1BC;
                func_8004FBB8(buf + 5, cur & 0xF, 2);
                break;
            case 1:
                *(Label *)D_801711F8 = D_8006E1C4;
                func_8004FBB8(buf + 5, (cur & 0xF0) >> 4, 2);
                break;
            case 2:
                *(Label *)D_801711F8 = D_8006E1CC;
                if (cur & 0x100) {
                    func_80055F5C(buf, D_8006E1D4);
                } else {
                    func_80055F5C(buf, D_8006E1D8);
                }
                break;
            }
            color = sel == i ? hl : 0;
            func_8004AD28(x, y + i * 8, D_801711F8, color);
        }
        func_8001E700(box, (s16)x, (s16)y, 0x40, 0x18, 5);
        if ((D_801C2120[0] | D_801C2120[1]) & 0x40) {
            break;
        }
    }
    func_80051890(2);
    *done = 0;
}
