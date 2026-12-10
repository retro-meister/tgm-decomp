#include "game.h"

void SsInitHot(void);
s16 g_next_sfx_voice;
u8 g_music_queue_read;
u8 g_music_queue_write;
u8 g_music_send_step;
u16 g_music_queue[8];
s16 g_vab_ids[8];
void SsVabClose(s16 id);
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
} SfxEntry;
SfxEntry *g_sfx_tables[8];
typedef struct {
    s16 unk_0;
    s16 pad[6];
} Unk8013C728;
Unk8013C728 g_sfx_echoes[2];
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

void Sound_CloseVab(s32 i);

s16 *D_800741AC = (void *)HW_PTR(0x1FB40040);

u16 *g_music_latch = (void *)HW_PTR(0x1FB60000);

void Sound_Init(void) {
    s32 i;

    g_music_queue_write = 0;
    g_music_queue_read = 0;
    g_music_send_step = 0;
    for (i = 0; i < 8; i++) {
        g_music_queue[i] = 0xFFFF;
    }
    for (i = 0; i < 16; i++) {
        VSync(0);
    }
    *D_800741AC = 0x4000;
    for (i = 0; i < 16; i++) {
        VSync(0);
    }
    SsInitHot();
    SsSetTickMode(1);
    SsStart();
    SsSetMVol(0x7F, 0x7F);
    g_next_sfx_voice = 8;
    for (i = 7; i >= 0; i--) {
        g_vab_ids[i] = -1;
    }
}

void Music_Update(void) {
    if (g_music_queue_read != g_music_queue_write) {
        switch (g_music_send_step) {
        case 2:
            g_music_send_step = 1;
            *g_music_latch = g_music_queue[g_music_queue_read] >> 8;
            break;
        case 1:
            g_music_send_step = 0;
            *g_music_latch = (u8)g_music_queue[g_music_queue_read];
            g_music_queue[g_music_queue_read] = 0xFFFF;
            g_music_queue_read = (g_music_queue_read + 1) & 7;
            break;
        case 0:
            g_music_send_step = 2;
            break;
        }
    }
}

void Music_Queue(s16 arg0) {
    if (!(g_debug_flags & 0x10)) {
        if (D_801C0068.unk_03 == 0 || (g_system_settings >> 6) & 1) {
            ((s16 *)g_music_queue)[g_music_queue_write] = arg0;
            g_music_queue_write = (g_music_queue_write + 1) & 7;
        }
    }
}

void Sound_SetMasterVolume(s16 arg0) {
    SpuCommonAttr s;

    s.mask = SPU_COMMON_MVOLL | SPU_COMMON_MVOLR | SPU_COMMON_MVOLMODEL |
             SPU_COMMON_MVOLMODER;
    s.mvolx.right = arg0;
    s.mvolx.left = arg0;
    s.mvol.right = arg0;
    s.mvol.left = arg0;
    s.mvolmode.right = 0;
    s.mvolmode.left = 0;
    SpuSetCommonAttr(&s);
}

void Sound_KeyOff(s16 arg0) {
    SsUtKeyOffV(arg0);
}

void Sound_StopAll(void) {
    SpuSetKey(0, 0xFFFFFF);
}

s32 Sound_LoadVab(s32 i, char *name, void *buf, SfxEntry *arg3) {
    s32 fd;
    s16 ret;
    s32 retry;

    g_sfx_tables[i] = arg3;
    retry = 3;
    do {
        Sound_CloseVab(i);
        fd = SsVabOpenHead(name, -1);
        if (fd >= 0) {
            if (SsVabTransBody(buf, fd) != fd) {
                fd = -1;
            }
            SsVabTransCompleted(1);
        }
        g_vab_ids[i] = fd;
        ret = fd;
    } while (ret < 0 && retry-- > 0);
    return ret < 0;
}

void Sound_CloseVab(s32 i) {
    if (g_vab_ids[i] >= 0) {
        SsVabClose(g_vab_ids[i]);
    }
    g_vab_ids[i] = -1;
}

void Sound_Play(s32 arg0, s32 arg1, s32 arg2) {
    SfxEntry *entry;
    s32 ch;
    s32 vol;

    ch = arg2;
    if (arg1 != 7 && D_801C0068.unk_03 != 0 && !((g_system_settings >> 6) & 1)) {
        return;
    }
    entry = &g_sfx_tables[arg0][arg1];
    if (ch < 0) {
        ch = g_next_sfx_voice++;
        if (g_next_sfx_voice >= 0x18) {
            g_next_sfx_voice = 8;
        }
    }
    vol = entry->unk_04;
    SsUtKeyOnV(ch, g_vab_ids[arg0], entry->unk_00, entry->unk_01, entry->unk_02, entry->unk_03, vol, vol);
}

void Sound_PlayScaled(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    SfxEntry *entry;
    s32 ch;
    s16 vol;

    ch = arg2;
    if (arg1 != 7 && D_801C0068.unk_03 != 0 && !((g_system_settings >> 6) & 1)) {
        return;
    }
    entry = &g_sfx_tables[arg0][arg1];
    if (ch < 0) {
        ch = g_next_sfx_voice++;
        if (g_next_sfx_voice >= 0x18) {
            g_next_sfx_voice = 8;
        }
    }
    vol = (entry->unk_04 * arg3) / 100;
    SsUtKeyOnV(ch, g_vab_ids[arg0], entry->unk_00, entry->unk_01, entry->unk_02, (s16)arg4, vol, vol);
}

void Sound_ResetEchoes(void) {
    s32 i;
    s16 v = -1;

    for (i = 1; i >= 0; i--) {
        g_sfx_echoes[i].unk_0 = v;
    }
}

static inline void play_sfx_ex(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    SfxEntry *entry;
    s32 ch;
    s16 vol;

    ch = arg2;
    if (arg1 != 7 && D_801C0068.unk_03 != 0 && !((g_system_settings >> 6) & 1)) {
        return;
    }
    entry = &g_sfx_tables[arg0][arg1];
    if (ch < 0) {
        ch = g_next_sfx_voice++;
        if (g_next_sfx_voice >= 0x18) {
            g_next_sfx_voice = 8;
        }
    }
    vol = (entry->unk_04 * arg3) / 100;
    SsUtKeyOnV(ch, g_vab_ids[arg0], entry->unk_00, entry->unk_01, entry->unk_02, (s16)arg4, vol, vol);
}

void Sound_UpdateEchoes(void) {
    s32 i;
    s16 pitch;
    SfxEcho *tbl;

    tbl = ((SfxEcho *)g_sfx_echoes);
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
        if (((Flash *)g_sfx_echoes)[i].timer < 0) {
            ((Flash *)g_sfx_echoes)[i].x = x;
            ((Flash *)g_sfx_echoes)[i].y = y;
            ((Flash *)g_sfx_echoes)[i].timer = (count - 1) * period;
            ((Flash *)g_sfx_echoes)[i].period = period;
            ((Flash *)g_sfx_echoes)[i].unk_08 = arg4;
            ((Flash *)g_sfx_echoes)[i].unk_0A = 100;
            ((Flash *)g_sfx_echoes)[i].unk_0C = arg5;
            return;
        }
    }
}
