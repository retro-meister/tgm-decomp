#include "game.h"

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
} SfxEntry;

typedef struct {
    s16 timer;
    s16 vab;
    s16 id;
    s16 interval;
    s16 vol_step;
    s16 vol;
    s16 pitch_step;
} SfxEcho;

void func_80065654(s16 ch, s16 vab, s16 prog, s16 tone, s16 note, s16 fine, s16 voll, s16 volr);

extern s16 D_8012B588;
extern SfxEntry *D_8013C708[];
extern SfxEcho D_8013C728[2];
extern s16 D_801C5C00[];

static inline void play_sfx_ex(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    SfxEntry *entry;
    s32 ch;
    s16 vol;

    ch = arg2;
    if (arg1 != 7 && D_801C0068.unk_03 != 0 && !((D_801859F0 >> 6) & 1)) {
        return;
    }
    entry = &D_8013C708[arg0][arg1];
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

    tbl = D_8013C728;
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
