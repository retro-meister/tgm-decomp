#include "game.h"

void func_800637A4(void);
void func_800639A4(s32 l, s32 r);
void func_80063C24(void);
void func_800652E4(s32 arg0);
extern s16 D_8012B588;
extern s8 D_8013C744;
extern s8 D_8013C745;
extern s8 D_8013C746;
extern u16 D_8013C748[8];
extern s16 D_801C5C00[8];
typedef struct {
    s32 mode;
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    s16 unk_0A;
    s16 unk_0C;
    s16 unk_0E;
    s16 pad[12];
} Unk800558DC;
void func_800558DC(Unk800558DC *arg);
void func_800659B4(s16 arg0);
extern s32 D_8013C708[];
s16 func_80068DD4(char *name, s32 mode);
s16 func_80069504(void *buf, s32 fd);
void func_800689D4(s16 id);
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
} SfxEntry;
void func_80065654(s16 ch, s16 vab, s16 prog, s16 tone, s16 note, s16 fine, s16 voll, s16 volr);
typedef struct {
    s16 unk_0;
    s16 pad[6];
} Unk8013C728;
extern Unk8013C728 D_8013C728[2];
typedef struct {
    s16 timer;
    s16 vab;
    s16 id;
    s16 interval;
    s16 vol_step;
    s16 vol;
    s16 pitch_step;
} SfxEcho;
typedef struct {
    s16 timer;
    s16 x;
    s16 y;
    s16 period;
    s16 unk_08;
    s16 unk_0A;
    s16 unk_0C;
} Flash;

void func_8003EFD8(s32 i);

s16 *D_800741AC = (void *)0x1FB40040;

u16 *D_800741B0 = (void *)0x1FB60000;

void func_8003EC28(void) {
    s32 i;

    D_8013C745 = 0;
    D_8013C744 = 0;
    D_8013C746 = 0;
    for (i = 0; i < 8; i++) {
        D_8013C748[i] = 0xFFFF;
    }
    for (i = 0; i < 16; i++) {
        func_8006289C(0);
    }
    *D_800741AC = 0x4000;
    for (i = 0; i < 16; i++) {
        func_8006289C(0);
    }
    func_800637A4();
    func_800652E4(1);
    func_80063C24();
    func_800639A4(0x7F, 0x7F);
    D_8012B588 = 8;
    for (i = 7; i >= 0; i--) {
        D_801C5C00[i] = -1;
    }
}

void func_8003ED18(void) {
    if ((*(u8 *)&D_8013C744) != (*(u8 *)&D_8013C745)) {
        switch ((*(u8 *)&D_8013C746)) {
        case 2:
            (*(u8 *)&D_8013C746) = 1;
            *D_800741B0 = D_8013C748[(*(u8 *)&D_8013C744)] >> 8;
            break;
        case 1:
            (*(u8 *)&D_8013C746) = 0;
            *D_800741B0 = (u8)D_8013C748[(*(u8 *)&D_8013C744)];
            D_8013C748[(*(u8 *)&D_8013C744)] = 0xFFFF;
            (*(u8 *)&D_8013C744) = ((*(u8 *)&D_8013C744) + 1) & 7;
            break;
        case 0:
            (*(u8 *)&D_8013C746) = 2;
            break;
        }
    }
}

void func_8003EDF4(s16 arg0) {
    if (!(D_801859A0 & 0x10)) {
        if (D_801C0068.unk_03 == 0 || (D_801859F0 >> 6) & 1) {
            ((s16 *)D_8013C748)[(*(u8 *)&D_8013C745)] = arg0;
            (*(u8 *)&D_8013C745) = ((*(u8 *)&D_8013C745) + 1) & 7;
        }
    }
}

void func_8003EE68(s16 arg0) {
    Unk800558DC s;

    s.mode = 15;
    s.unk_0E = arg0;
    s.unk_0C = arg0;
    s.unk_06 = arg0;
    s.unk_04 = arg0;
    s.unk_0A = 0;
    s.unk_08 = 0;
    func_800558DC(&s);
}

void func_8003EEA8(s16 arg0) {
    func_800659B4(arg0);
}

void func_8003EECC(void) {
    SpuSetKey(0, 0xFFFFFF);
}

s32 func_8003EEF4(s32 i, char *name, void *buf, s32 arg3) {
    s32 fd;
    s16 ret;
    s32 retry;

    D_8013C708[i] = arg3;
    retry = 3;
    do {
        func_8003EFD8(i);
        fd = func_80068DD4(name, -1);
        if (fd >= 0) {
            if (func_80069504(buf, fd) != fd) {
                fd = -1;
            }
            func_800696B4(1);
        }
        D_801C5C00[i] = fd;
        ret = fd;
    } while (ret < 0 && retry-- > 0);
    return ret < 0;
}

void func_8003EFD8(s32 i) {
    if (D_801C5C00[i] >= 0) {
        func_800689D4(D_801C5C00[i]);
    }
    D_801C5C00[i] = -1;
}

void func_8003F028(s32 arg0, s32 arg1, s32 arg2) {
    SfxEntry *entry;
    s32 ch;
    s32 vol;

    ch = arg2;
    if (arg1 != 7 && D_801C0068.unk_03 != 0 && !((D_801859F0 >> 6) & 1)) {
        return;
    }
    entry = &((SfxEntry * *)D_8013C708)[arg0][arg1];
    if (ch < 0) {
        ch = D_8012B588++;
        if (D_8012B588 >= 0x18) {
            D_8012B588 = 8;
        }
    }
    vol = entry->unk_04;
    func_80065654(ch, D_801C5C00[arg0], entry->unk_00, entry->unk_01, entry->unk_02, entry->unk_03, vol, vol);
}

void func_8003F114(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    SfxEntry *entry;
    s32 ch;
    s16 vol;

    ch = arg2;
    if (arg1 != 7 && D_801C0068.unk_03 != 0 && !((D_801859F0 >> 6) & 1)) {
        return;
    }
    entry = &((SfxEntry * *)D_8013C708)[arg0][arg1];
    if (ch < 0) {
        ch = D_8012B588++;
        if (D_8012B588 >= 0x18) {
            D_8012B588 = 8;
        }
    }
    vol = (entry->unk_04 * arg3) / 100;
    func_80065654(ch, D_801C5C00[arg0], entry->unk_00, entry->unk_01, entry->unk_02, (s16)arg4, vol, vol);
}

void func_8003F23C(void) {
    s32 i;
    s16 v = -1;

    for (i = 1; i >= 0; i--) {
        D_8013C728[i].unk_0 = v;
    }
}

static inline void play_sfx_ex(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    SfxEntry *entry;
    s32 ch;
    s16 vol;

    ch = arg2;
    if (arg1 != 7 && D_801C0068.unk_03 != 0 && !((D_801859F0 >> 6) & 1)) {
        return;
    }
    entry = &((SfxEntry * *)D_8013C708)[arg0][arg1];
    if (ch < 0) {
        ch = D_8012B588++;
        if (D_8012B588 >= 0x18) {
            D_8012B588 = 8;
        }
    }
    vol = (entry->unk_04 * arg3) / 100;
    func_80065654(ch, D_801C5C00[arg0], entry->unk_00, entry->unk_01, entry->unk_02, (s16)arg4, vol, vol);
}

void func_8003F268(void) {
    s32 i;
    s16 pitch;
    SfxEcho *tbl;

    tbl = ((SfxEcho *)D_8013C728);
    for (i = 0; i < 2; i++) {
        SfxEcho *p = &tbl[i];
        if (p->timer >= 0) {
            if ((p->timer % p->interval) == 0) {
                pitch = (p->timer / p->interval) * p->pitch_step;
                if (pitch < 0) {
                    pitch = 0;
                }
                play_sfx_ex(p->vab, p->id, -1, p->vol, pitch);
                p->vol -= p->vol_step;
                if (p->vol < 0) {
                    p->vol = 0;
                }
            }
            p->timer--;
        }
    }
}

void func_8003F474(s16 x, s16 y, s16 count, s16 period, s16 arg4, s16 arg5) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (((Flash *)D_8013C728)[i].timer < 0) {
            ((Flash *)D_8013C728)[i].x = x;
            ((Flash *)D_8013C728)[i].y = y;
            ((Flash *)D_8013C728)[i].timer = (count - 1) * period;
            ((Flash *)D_8013C728)[i].period = period;
            ((Flash *)D_8013C728)[i].unk_08 = arg4;
            ((Flash *)D_8013C728)[i].unk_0A = 100;
            ((Flash *)D_8013C728)[i].unk_0C = arg5;
            return;
        }
    }
}
