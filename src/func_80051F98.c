#include "game.h"

typedef struct {
    u8 state;
    u8 pad_01[3];
    s16 timer;
    s16 holdL;
    s16 holdR;
    s16 rptL;
    s16 rptR;
    char name[5];
    u8 unk_13;
    u8 pad_14[2];
    s16 cursor;
    s16 idx;
} NameEntry;

extern char *D_8007A1E8[];
extern u16 D_800705FC[];
extern char *D_8007A2A0[];

s32 func_800469F0(s32 value);
void func_80045088(void);
void func_80052BF8(s32 arg0);
void func_80052D1C(NameEntry *arg0, PlayerState *p);
void func_80052A88(NameEntry *entry, u8 player);
void func_800526CC(NameEntry *e, PlayerState *p);
void func_800527B0(NameEntry *n, PlayerState *p);

s32 func_80051F98(NameEntry *e, PlayerState *p) {
    if (e->state != 0) {
        func_80052D1C(e, p);
        func_80052A88(e, p->unk_34);
        if (e->state == 1) {
            if (--e->timer == 0) {
                e->name[e->cursor] = 'y';
                e->state = 2;
            }
        }
    }
    switch (e->state) {
    case 0:
        func_800469F0(0);
        if (D_801C1208 & 8) {
            e->unk_13 = 0;
            return 0;
        }
        func_8003F028(0, 9, -1);
        func_80052BF8(p->unk_34);
        e->timer = 1800;
        *(u16 *)e->name = D_800705FC[0];
        e->holdL = !e->holdR;
        e->rptL = !e->rptR;
        e->cursor = 0;
        e->idx = 0;
        e->state++;
        break;
    case 1:
        if (!(D_801C2128[p->unk_34] & 0x10)) {
            if (D_801C2120[p->unk_34] & 0x80) {
                if (e->name[e->cursor] == 'y') {
                    e->state++;
                    break;
                }
                if (e->name[e->cursor] == 'z') {
                    if (e->cursor > 0) {
                        e->name[e->cursor] = 0;
                        if (--e->cursor == 0) {
                            e->idx = 0;
                            e->name[e->cursor] = *D_8007A1E8[0];
                        }
                    }
                } else if (e->cursor < 3) {
                    e->cursor++;
                }
                if (e->cursor == 3) {
                    e->idx = 46;
                    e->name[e->cursor] = *D_8007A2A0[0];
                } else {
                    e->name[e->cursor] = *D_8007A1E8[e->idx];
                }
                e->name[e->cursor + 1] = 0;
            }
        }
        if (!(D_801C2128[p->unk_34] & 0x80)) {
            if (D_801C2120[p->unk_34] & 0x10) {
                if (e->cursor > 0 && e->cursor < 4) {
                    e->name[e->cursor] = 0;
                    e->cursor--;
                }
            }
        }
        if (D_801C2128[p->unk_34] & 0x2000) {
            if (e->holdL < 30) {
                e->holdL++;
            }
        } else {
            e->holdL = 0;
        }
        if ((D_801C2128[p->unk_34] & 0x2000) && e->holdL >= 30) {
            if (e->rptL < 5) {
                e->rptL++;
            }
        }
        if ((D_801C2120[p->unk_34] & 0x2000) ||
            ((D_801C2128[p->unk_34] & 0x2000) && e->holdL >= 30)) {
            if ((D_801C2128[p->unk_34] & 0x2000) && e->holdL >= 30) {
                if (e->rptL < 5) {
                    break;
                }
                e->rptL = 0;
            }
            if (e->cursor == 3) {
                e->idx = (e->idx == 47) ? 46 : 47;
            } else {
                if (++e->idx >= 48) {
                    e->idx = 0;
                }
                if (e->cursor == 0 && e->idx == 47) {
                    e->idx = 0;
                }
            }
            e->name[e->cursor] = *D_8007A1E8[e->idx];
            e->name[e->cursor + 1] = 0;
        }
        if (D_801C2128[p->unk_34] & 0x8000) {
            if (e->holdR < 30) {
                e->holdR++;
            }
        } else {
            e->holdR = 0;
        }
        if ((D_801C2128[p->unk_34] & 0x8000) && e->holdR >= 30) {
            if (e->rptR < 5) {
                e->rptR++;
            }
        }
        if ((D_801C2120[p->unk_34] & 0x8000) ||
            ((D_801C2128[p->unk_34] & 0x8000) && e->holdR >= 30)) {
            if ((D_801C2128[p->unk_34] & 0x8000) && e->holdR >= 30) {
                if (e->rptR < 5) {
                    break;
                }
                e->rptR = 0;
            }
            if (e->cursor == 3) {
                e->idx = (e->idx == 47) ? 46 : 47;
            } else {
                if (--e->idx < 0) {
                    e->idx = 47;
                }
                if (e->cursor == 0 && e->idx == 47) {
                    e->idx = 46;
                }
            }
            e->name[e->cursor] = *D_8007A1E8[e->idx];
            e->name[e->cursor + 1] = 0;
        }
        break;
    case 2:
        func_800526CC(e, p);
        func_800527B0(e, p);
        e->state++;
        break;
    case 3:
        func_80045088();
        e->holdL = 120;
        e->state++;
        break;
    case 4:
        if (--e->holdL == 0) {
            e->unk_13 = 0;
            return 0;
        }
        break;
    }
    return 1;
}
