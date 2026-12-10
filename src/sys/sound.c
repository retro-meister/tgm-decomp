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
    u8 prog;
    u8 tone;
    u8 note;
    u8 fine;
    u8 vol;
} SfxEntry;
SfxEntry *g_sfx_tables[8];
typedef struct {
    s16 timer;
    s16 pad[6];
} SfxEchoSlot;
SfxEchoSlot g_sfx_echoes[2];
typedef struct {
    s16 timer;
    s16 vab;
    s16 id;
    s16 interval;
    s16 vol_step;
    s16 vol;
    s16 pitch_step;
} SfxEcho;

void Sound_CloseVab(s32 i);

s16 *g_zn_reg_1FB40040 = (void *)HW_PTR(0x1FB40040);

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
    *g_zn_reg_1FB40040 = 0x4000;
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

void Music_Queue(s16 id) {
    if (!(g_debug_flags & 0x10)) {
        if (g_sys.attract == 0 || (g_system_settings >> 6) & 1) {
            ((s16 *)g_music_queue)[g_music_queue_write] = id;
            g_music_queue_write = (g_music_queue_write + 1) & 7;
        }
    }
}

void Sound_SetMasterVolume(s16 vol) {
    SpuCommonAttr s;

    s.mask = SPU_COMMON_MVOLL | SPU_COMMON_MVOLR | SPU_COMMON_MVOLMODEL |
             SPU_COMMON_MVOLMODER;
    s.mvolx.right = vol;
    s.mvolx.left = vol;
    s.mvol.right = vol;
    s.mvol.left = vol;
    s.mvolmode.right = 0;
    s.mvolmode.left = 0;
    SpuSetCommonAttr(&s);
}

void Sound_KeyOff(s16 voice) {
    SsUtKeyOffV(voice);
}

void Sound_StopAll(void) {
    SpuSetKey(0, 0xFFFFFF);
}

s32 Sound_LoadVab(s32 i, char *header, void *body, SfxEntry *table) {
    s32 fd;
    s16 ret;
    s32 retry;

    g_sfx_tables[i] = table;
    retry = 3;
    do {
        Sound_CloseVab(i);
        fd = SsVabOpenHead(header, -1);
        if (fd >= 0) {
            if (SsVabTransBody(body, fd) != fd) {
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

void Sound_Play(s32 bank, s32 id, s32 voice) {
    SfxEntry *entry;
    s32 ch;
    s32 vol;

    ch = voice;
    if (id != 7 && g_sys.attract != 0 && !((g_system_settings >> 6) & 1)) {
        return;
    }
    entry = &g_sfx_tables[bank][id];
    if (ch < 0) {
        ch = g_next_sfx_voice++;
        if (g_next_sfx_voice >= 0x18) {
            g_next_sfx_voice = 8;
        }
    }
    vol = entry->vol;
    SsUtKeyOnV(ch, g_vab_ids[bank], entry->prog, entry->tone, entry->note, entry->fine, vol, vol);
}

void Sound_PlayScaled(s32 bank, s32 id, s32 voice, s32 volume, s32 pitch) {
    SfxEntry *entry;
    s32 ch;
    s16 vol;

    ch = voice;
    if (id != 7 && g_sys.attract != 0 && !((g_system_settings >> 6) & 1)) {
        return;
    }
    entry = &g_sfx_tables[bank][id];
    if (ch < 0) {
        ch = g_next_sfx_voice++;
        if (g_next_sfx_voice >= 0x18) {
            g_next_sfx_voice = 8;
        }
    }
    vol = (entry->vol * volume) / 100;
    SsUtKeyOnV(ch, g_vab_ids[bank], entry->prog, entry->tone, entry->note, (s16)pitch, vol, vol);
}

void Sound_ResetEchoes(void) {
    s32 i;
    s16 v = -1;

    for (i = 1; i >= 0; i--) {
        g_sfx_echoes[i].timer = v;
    }
}

static inline void play_sfx_ex(s32 bank, s32 id, s32 voice, s32 volume, s32 pitch) {
    SfxEntry *entry;
    s32 ch;
    s16 vol;

    ch = voice;
    if (id != 7 && g_sys.attract != 0 && !((g_system_settings >> 6) & 1)) {
        return;
    }
    entry = &g_sfx_tables[bank][id];
    if (ch < 0) {
        ch = g_next_sfx_voice++;
        if (g_next_sfx_voice >= 0x18) {
            g_next_sfx_voice = 8;
        }
    }
    vol = (entry->vol * volume) / 100;
    SsUtKeyOnV(ch, g_vab_ids[bank], entry->prog, entry->tone, entry->note, (s16)pitch, vol, vol);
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

void Sound_StartEcho(s16 vab, s16 id, s16 count, s16 interval, s16 vol_step, s16 pitch_step) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (((SfxEcho *)g_sfx_echoes)[i].timer < 0) {
            ((SfxEcho *)g_sfx_echoes)[i].vab = vab;
            ((SfxEcho *)g_sfx_echoes)[i].id = id;
            ((SfxEcho *)g_sfx_echoes)[i].timer = (count - 1) * interval;
            ((SfxEcho *)g_sfx_echoes)[i].interval = interval;
            ((SfxEcho *)g_sfx_echoes)[i].vol_step = vol_step;
            ((SfxEcho *)g_sfx_echoes)[i].vol = 100;
            ((SfxEcho *)g_sfx_echoes)[i].pitch_step = pitch_step;
            return;
        }
    }
}
