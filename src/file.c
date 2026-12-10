#include "game.h"

typedef struct {
    char name[0x18];
    u32 offset;
    s32 size;
} RomEntry;
typedef struct {
    s32 bank;
    union {
        u32 *w;
        u16 *h;
    } ptr;
    s32 size;
    s32 saved0;
    s32 saved2;
    s32 saved3;
} RomReader;
void ZnBusRegSet(s32 arg0, s32 arg1);
s32 ZnBusRegGet(s32 arg0);
RomReader g_rom_reader;
RomEntry g_rom_directory[0x200];
typedef struct {
    s32 w[8];
} Block32;
s32 close(s32 fd);
s32 PCopen(char *name, s32 mode, s32 arg2);
void PCclose(s32 fd);
s32 PCwrite(s32 fd, void *buf, s32 size);
typedef struct {
    u8 pos[4];
    u32 size;
    char name[16];
} CdlFILE;
typedef struct {
    s16 state;
    u8 pad_02[0x6];
    s32 *dst;
    u8 pad_0C[0x4];
    char *filename;
    s32 fd;
    CdlFILE file;
    RomReader rom;
} FileLoader;
s32 CdControl(u8 com, u8 *param, u8 *result);
CdlFILE *CdSearchFile(CdlFILE *fp, char *name);
s32 CdRead(s32 sectors, void *buf, s32 mode);
s32 CdReadSync(s32 mode, u8 *result);
u8 g_cd_mode;
SprtPair g_bg_sprites[2];
typedef struct {
    s16 unk_00;
    s16 unk_02;
    u8 *unk_04;
    u8 *unk_08;
    s16 unk_0C;
    char *unk_10;
} BgLoader;
BgLoader g_bg_loader;
u8 g_bg_vs_fade_state;

s32 File_Open(char *name);
s32 File_ReadAll(u32 *dst);
void File_Release(void);
s32 RomFile_Write(void *name);
void Loader_StepRom(s16 *state);
s32 Loader_OpenRom(FileLoader *name);
s32 Loader_ReadRom(FileLoader *loader);
void Background_InitSprites(void);
u8 *Background_GetLoader(void);

char g_file_prefix[] = { 0, 0, 0, 0 };

extern char *g_bg_files[10];
extern RECT g_bg_rects[2];
extern s32 g_bg_page;
extern s32 g_bg_dim;
extern s32 g_bg_vs_fade;

s32 File_Load(void *dst, char *name) {
    s32 ret;

    DrawSync(0);
    strcpy((char *)HW_PTR(0x1F800000), g_file_prefix);
    strcat((char *)HW_PTR(0x1F800000), name);
    if (File_Open(name) == -1) {
        File_Release();
        return -1;
    }
    ret = File_ReadAll(dst);
    File_Release();
    if (g_sys.eeprom_busy == 0) {
        COUNTRY_ROM_ENTRY(void (*)(void *, char *))(dst, name);
    }
    return ret;
}

s32 File_Open(char *name) {
    s32 i;
    RomEntry *entry;

    g_rom_reader.saved0 = ZnBusRegGet(0);
    ZnBusRegSet(0, (g_rom_reader.saved0 & ~0xF0) | 0x20);
    g_rom_reader.saved2 = ZnBusRegGet(2);
    ZnBusRegSet(2, (g_rom_reader.saved2 & ~0x2FF) | 0x267);
    g_rom_reader.saved3 = ZnBusRegGet(3);
    ZnBusRegSet(3, (g_rom_reader.saved3 & ~0x2FF) | 0x267);

    entry = g_rom_directory;
    for (i = 0; i < 0x200; entry++, i++) {
        if (entry->name[0] == 0) {
            break;
        }
        if (strcmp(entry->name, name) == 0) {
            g_rom_reader.bank = (entry->offset - 0x1F400000) >> 22;
            if ((s32)entry->offset < 0x5FB80000) {
                g_rom_reader.ptr.w = (u32 *)((entry->offset & 0x3FFFFF) + HW_PTR(0x1F400000));
            } else {
                g_rom_reader.ptr.w = (u32 *)HW_ADDR(entry->offset);
            }
            g_rom_reader.size = entry->size;
            ROM_SET_BANK(g_rom_reader.bank);
            return 0;
        }
    }
    return -1;
}

s32 File_Read16(u16 *dst, s32 size) {
    s32 n;

    while (size >= 0x400) {
        for (n = 0x400; n != 0; n -= 2) {
            *dst++ = *g_rom_reader.ptr.h++;
        }
        if (HW_PS1(g_rom_reader.ptr.w) > 0x1F7FFFFF) {
            g_rom_reader.bank++;
            g_rom_reader.ptr.w = (u32 *)HW_PTR(0x1F400000);
            ROM_SET_BANK(g_rom_reader.bank);
        }
        size -= 0x400;
    }
    for (; size > 0; size -= 2) {
        *dst++ = *g_rom_reader.ptr.h++;
    }
    return g_rom_reader.size;
}

s32 File_ReadAll(u32 *dst) {
    s32 n;

    n = g_rom_reader.size;
    if (HW_PS1(g_rom_reader.ptr.w) < 0x5FB80000) {
        if ((HW_PS1(g_rom_reader.ptr.w) & 0xFFC00000) == ((HW_PS1(g_rom_reader.ptr.w) + n) & 0xFFC00000)) {
            for (; n != 0; n -= 4) {
                *dst++ = *g_rom_reader.ptr.w++;
            }
        } else {
            for (; n != 0; n -= 4) {
                *dst++ = *g_rom_reader.ptr.w++;
                if (HW_PS1(g_rom_reader.ptr.w) > 0x1F7FFFFF) {
                    g_rom_reader.bank++;
                    ROM_SET_BANK(g_rom_reader.bank);
                    g_rom_reader.ptr.w = (u32 *)HW_PTR(0x1F400000);
                }
            }
        }
    } else {
        g_rom_reader.ptr.w = (u32 *)HW_ADDR(HW_PS1(g_rom_reader.ptr.w) - 0x40000000);
        for (; n != 0; n -= 4) {
            *dst++ = *g_rom_reader.ptr.w++;
        }
    }
    return g_rom_reader.size;
}

void File_Release(void) {
}

void Tim_Load(u32 *addr, s32 id) {
    TIM_IMAGE tim;

    OpenTIM(addr);
    ReadTIM(&tim);
    DrawSync(0);
    switch (id) {
    case 1:
        tim.prect->x += 0x80;
        tim.crect->y += 2;
        break;
    case 2:
        tim.prect->x += 0x80;
        tim.crect->x += 0x80;
        break;
    case 8:
        tim.prect->x = 0;
        tim.prect->y = 0x200;
        tim.crect->x = 0x100;
        tim.crect->y = 0x200;
        break;
    case 16:
        tim.prect->x = 0x340;
        tim.prect->y = 0;
        tim.crect->x = 0x110;
        tim.crect->y = 0x1F0;
        break;
    case 17:
        tim.prect->x = 0x340;
        tim.prect->y = 0x80;
        tim.crect->x = 0x120;
        tim.crect->y = 0x1F0;
        break;
    case 32:
        tim.prect->y += 0x200;
        break;
    case 34:
        tim.prect->x += 0x40;
        tim.prect->y += 0x200;
        break;
    case 33:
        tim.prect->y += 0x200;
        tim.prect->x += 0x80;
        break;
    case 35:
        tim.prect->x += 0xC0;
        tim.prect->y += 0x200;
        break;
    case 48:
        tim.prect->y += 0x300;
        tim.crect->y += 0x200;
        break;
    }
    LoadImage(tim.prect, tim.paddr);
    if ((id < 0x20 || id == 0x30) && (tim.mode & 8)) {
        LoadImage(tim.crect, tim.caddr);
    }
    DrawSync(0);
}

void Vram_LoadTiles(u32 *data, s32 count, s16 x, s16 y) {
    RECT rect;
    s32 i;

    rect.x = x;
    rect.y = y;
    rect.w = 8;
    rect.h = 0x20;
    for (i = 0; i < count; i++) {
        LoadImage(&rect, data);
        rect.y += 0x20;
        if ((u8)rect.y == 0) {
            rect.y = y;
            rect.x += 8;
        }
        data += 0x80;
    }
}

void Vram_LoadLines(u32 *data, s32 count, s16 x, s16 y) {
    RECT rect;
    s32 i;

    rect.x = x;
    rect.y = y;
    rect.w = 0x10;
    rect.h = 1;
    for (i = 0; i < count; i++) {
        LoadImage(&rect, data);
        rect.x += 0x10;
        if ((rect.x % 512) == 0) {
            rect.x = x;
            rect.y++;
        }
        data += 8;
    }
}

void File_InitDirectory(void) {
    Block32 *src = (Block32 *)HW_PTR(0x1F3F8000);
    s32 i;

    for (i = 0; i < 0x200; i++) {
        ((Block32 *)&g_rom_directory)[i] = src[i];
    }
    if (g_sys.eeprom_busy == 0) {
        COUNTRY_ROM_ENTRY(void (*)(s32, s32))(0, 0);
    }
}

void Country_ReadDebugFlag(void) {
    if (*(u8 *)HW_PTR(0x1FBFFFFE) & 1) {
        g_debug_flags |= 1;
    } else {
        g_debug_flags &= ~1;
    }
}

void Country_ReadRegion(void) {
    g_sys.region = *(u8 *)HW_PTR(0x1FBFFFFF);
}

s16 RomFile_Dump(void *data, u16 chip) {
    sprintf((char *)HW_PTR(0x1F800000), "sim:ROMFILE/ATE%04X.ROM", chip);
    sprintf((char *)HW_PTR(0x1F800080), "sim:ROMFILE/ATE%04X.SUM", chip);
    return RomFile_Write(data);
}

s32 RomFile_Write(void *data) {
    s32 fd;
    u32 i;
    s32 j;
    u16 *p16;
    u8 *p8;
    u16 sum16;
    u16 sum8;
    u16 *out;

    p16 = (u16 *)data;
    p8 = (u8 *)data;
    sum16 = 0;
    sum8 = 0;
    out = (u16 *)HW_PTR(0x1F800100);
    fd = open((char *)HW_PTR(0x1F800000), 0x200);
    if (fd == -1) {
        return 1;
    }
    write(fd, data, 0x80000);
    close(fd);
    for (i = 0; i < 0x40000; i++) {
        sum16 += *p16++;
    }
    for (j = 0; j < 0x80000; j++) {
        sum8 += *p8++;
    }
    fd = open((char *)HW_PTR(0x1F800080), 0x200);
    if (fd == -1) {
        return 1;
    }
    sprintf((char *)HW_PTR(0x1F800100), "WORD= %04XH\nBYTE= %04XH\n", sum16, sum8);
    write(fd, (void *)HW_PTR(0x1F800100), 0x18);
    close(fd);
    out[0] = sum16;
    out[1] = sum8;
    return 0;
}

void Background_StepLoad(void) {
    Loader_StepRom(Background_GetLoader());
}

void Loader_StepPc(FileLoader *loader) {
    s32 len;
    s32 *dst;
    s32 *src;

    switch (loader->state) {
    case 1:
        if (loader->fd != 0) {
            PCclose(loader->fd);
            loader->fd = 0;
        }
        strcpy((char *)HW_PTR(0x1F800000), loader->filename);
        loader->fd = PCopen((char *)HW_PTR(0x1F800000), 0, 0);
        if (loader->fd == -1) {
            Text_Print(0x96, 0x1E, "OPEN ERROR", 2);
            return;
        }
        loader->state = 2;
        return;
    case 2:
        if ((len = PCwrite(loader->fd, (void *)RAM_PTR(0x807F0000), 0x8000)) == 0) {
            PCclose(loader->fd);
            loader->fd = 0;
            loader->state = 3;
            return;
        } else {
            s32 i;
            dst = loader->dst;
            src = (s32 *)RAM_PTR(0x807F0000);
            for (i = len; i > 0; i -= 4) {
                *dst++ = *src++;
            }
            loader->dst = dst;
            return;
        }
    }
}

void Loader_StepCd(FileLoader *loader) {
    if (loader->state == 0) {
        return;
    }
    switch (loader->state) {
    case 0:
        break;
    case 1:
        strcpy((char *)HW_PTR(0x1F800000), g_file_prefix);
        strcat((char *)HW_PTR(0x1F800000), loader->filename);
        if (CdSearchFile(&loader->file, (char *)HW_PTR(0x1F800000)) != 0) {
            g_cd_mode = 0x80;
            CdControl(0xE, &g_cd_mode, 0);
            CdControl(2, loader->file.pos, 0);
            loader->state = 2;
            break;
        }
        loader->state = 3;
        break;
    case 2:
        CdRead((loader->file.size + 0x7FF) >> 11, loader->dst, g_cd_mode);
        CdReadSync(0, 0);
        loader->state = 3;
        break;
    case 3:
        loader->state = 0;
        break;
    }
}

void Loader_StepRom(s16 *state) {
    switch (*state) {
    case 0:
        break;
    case 1:
        if (Loader_OpenRom(state)) {
            *state = 0;
        } else {
            *state = 2;
        }
        break;
    case 2:
        if (Loader_ReadRom(state) == 0) {
            *state = 3;
        }
        break;
    }
}

s32 Loader_OpenRom(FileLoader *loader) {
    s32 i;
    RomEntry *entry;

    loader->rom.saved0 = ZnBusRegGet(0);
    ZnBusRegSet(0, (loader->rom.saved0 & ~0xF0) | 0x20);
    loader->rom.saved2 = ZnBusRegGet(2);
    ZnBusRegSet(2, (loader->rom.saved2 & ~0x2FF) | 0x267);
    loader->rom.saved3 = ZnBusRegGet(3);
    ZnBusRegSet(3, (loader->rom.saved3 & ~0x2FF) | 0x267);

    entry = ((RomEntry *)&g_rom_directory);
    for (i = 0; i < 0x200; i++, entry++) {
        if (entry->name[0] == 0) {
            break;
        }
        if (strcmp(entry->name, loader->filename) == 0) {
            loader->rom.bank = 0;
            loader->rom.ptr.w = (u32 *)HW_ADDR(entry->offset);
            ROM_SET_BANK(loader->rom.bank);
            loader->rom.size = entry->size;
            return 0;
        }
    }
    return -1;
}

s32 Loader_ReadRom(FileLoader *r) {
    s32 *dst = r->dst;
    s32 n = 0;

    do {
        if (r->rom.size <= 0) {
            return 0;
        }
        n++;
        *dst++ = *r->rom.ptr.h++;
        r->rom.size -= 2;
        if (HW_PS1(r->rom.ptr.w) > 0x1F7FFFFF) {
            r->rom.bank++;
            ROM_SET_BANK(r->rom.bank);
            r->rom.ptr.w = (u32 *)HW_PTR(0x1F400000);
        }
    } while (n < 0x8000);
    r->dst = dst;
    return 1;
}

char *Background_GetName(s32 n) {
    s32 i;

    if (n >= 0) {
        if (n < 10) {
            i = n;
        } else {
            i = 9;
        }
    } else {
        i = 0;
    }
    return g_bg_files[i];
}

s32 Background_Load(s32 n) {
    s32 i;

    g_bg_page = 0;
    g_bg_dim = 0;
    if (n != -1 && (n & 0x100)) {
        g_bg_dim = 1;
        n -= 0x100;
    }
    if (n < 0) {
        g_scene.bg = 0;
    } else {
        g_scene.bg = n;
    }
    if (n >= 10) {
        g_scene.bg = 9;
    }
    for (i = 0; i < 10; i++) {
        if (File_Load((void *)RAM_PTR(0x801C9000), g_bg_files[g_scene.bg]) >= 0) {
            break;
        }
    }
    Background_Upload((u32 *)RAM_PTR(0x801C9000));
    Background_InitSprites();
    return 1;
}

void Background_InitSprites(void) {
    s16 i;
    s16 j;
    s16 x;
    SprtPair *p;
    SPRT *s;

    for (i = 0; i < 2; i++) {
        p = &g_bg_sprites[i];
        for (j = 0; j < 2; j++) {
            x = g_bg_rects[j].x + g_bg_page * 0xC0;
            SetDrawTPage(&p->tpage[j], 1, 0, GetTPage(1, 1, j != 0 ? x - 0x80 : x, g_bg_rects[j].y) & 0xFFFF);
            s = &p->sprt[j];
            SetSprt(s);
            s->clut = (g_bg_page + 0x1E2) << 6;
            s->x0 = g_bg_rects[j].x - 0x140;
            s->y0 = 0;
            if (g_bg_dim != 0) {
                s->r0 = 0x60;
                s->g0 = 0x60;
                s->b0 = 0x60;
            } else {
                s->r0 = 0x80;
                s->g0 = 0x80;
                s->b0 = 0x80;
            }
            (&p->sprt[j])->u0 = 0;
            (&p->sprt[j])->v0 = 0;
            (&p->sprt[j])->w = g_bg_rects[j].w;
            (&p->sprt[j])->h = g_bg_rects[j].h;
        }
    }
}

void Background_StartLoad(s16 state, s16 n) {
    char buf[64];
    g_bg_loader.unk_00 = state;
    g_bg_loader.unk_0C = n;
    g_bg_loader.unk_04 = RAM_PTR(0x801C9000);
    g_bg_loader.unk_08 = RAM_PTR(0x801C9000);
    g_bg_loader.unk_02 = g_bg_page ^ 1;
    g_bg_loader.unk_10 = g_bg_files[n];
}

u8 *Background_GetLoader(void) {
    return ((u8 *)&g_bg_loader);
}

void Background_Draw(void) {
    s32 i;
    SprtPair *p = &g_bg_sprites[g_db_index];

    for (i = 0; i < 2; i++) {
        Ot_AddPrim(&g_db->ot[0x80], &p->sprt[i]);
        Ot_AddPrim(&g_db->ot[0x80], &p->tpage[i]);
    }
}

static inline s32 clamp8(s32 x) {
    s32 v;

    if (x >= 0) {
        v = 0xFF;
        if (x < 0x100) {
            v = x;
        }
    } else {
        v = 0;
    }
    return v;
}

static inline s32 load_font(s32 n) {
    s32 i;

    g_bg_page = 0;
    g_bg_dim = 0;
    if (n != -1 && (n & 0x100)) {
        g_bg_dim = 1;
        n -= 0x100;
    }
    if (n < 0) {
        g_scene.bg = 0;
    } else {
        g_scene.bg = n;
    }
    if (n >= 10) {
        g_scene.bg = 9;
    }
    for (i = 0; i < 10; i++) {
        if (File_Load((void *)RAM_PTR(0x801C9000), g_bg_files[g_scene.bg]) >= 0) {
            break;
        }
    }
    Background_Upload((u32 *)RAM_PTR(0x801C9000));
    Background_InitSprites();
    return 1;
}

s32 Background_UpdateVsFade(void) {
    s32 i;
    s32 j;
    s32 r;
    s32 g;
    s32 b;
    SPRT *s;
    SprtPair *p;
    u8 *state = &g_bg_vs_fade_state;

    if (!(g_mode_flags_latched & 8)) {
        g_bg_vs_fade = 0;
        return 0;
    }
    if (g_bg_vs_fade == 0) {
        *state = 0;
        g_bg_vs_fade = 1;
    }
    p = &g_bg_sprites[g_db_index];
    switch (*state) {
    case 0:
        for (i = 0; i < 2; i++) {
            s = &p->sprt[i];
            r = s->r0;
            g = s->g0;
            b = s->b0;
            r += 0x10;
            g += 0x10;
            b += 0x10;
            r = clamp8(r);
            g = clamp8(g);
            b = clamp8(b);
            s->r0 = r;
            s->g0 = g;
            s->b0 = b;
        }
        if (r >= 0xFF && g >= 0xFF && b >= 0xFF) {
            (*state)++;
        }
        break;
    case 1:
        for (i = 0; i < 2; i++) {
            s = &p->sprt[i];
            r = s->r0;
            g = s->g0;
            b = s->b0;
            r -= 0x20;
            g -= 0x20;
            b -= 0x20;
            r = clamp8(r);
            g = clamp8(g);
            b = clamp8(b);
            s->r0 = r;
            s->g0 = g;
            s->b0 = b;
        }
        if (r <= 0 && g <= 0 && b <= 0) {
            (*state)++;
            load_font(-1);
            for (j = 0; j < 2; j++) {
                p = &g_bg_sprites[j];
                for (i = 0; i < 2; i++) {
                    p->sprt[i].r0 = 0;
                    p->sprt[i].g0 = 0;
                    p->sprt[i].b0 = 0;
                }
            }
        }
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            s = &p->sprt[i];
            r = s->r0;
            g = s->g0;
            b = s->b0;
            r += 0x20;
            g += 0x20;
            b += 0x20;
            r = clamp8(r);
            g = clamp8(g);
            b = clamp8(b);
            s->r0 = r;
            s->g0 = g;
            s->b0 = b;
        }
        if (r >= 0x80 && g >= 0x80 && b >= 0x80) {
            (*state)++;
        }
        break;
    case 3:
        for (j = 0; j < 2; j++) {
            p = &g_bg_sprites[j];
            for (i = 0; i < 2; i++) {
                p->sprt[i].r0 = 0x80;
                p->sprt[i].g0 = 0x80;
                p->sprt[i].b0 = 0x80;
            }
        }
        (*state)++;
        break;
    }
    return g_bg_vs_fade;
}

void Background_Upload(u32 *tim_data) {
    TIM_IMAGE tim;

    OpenTIM(tim_data);
    ReadTIM(&tim);
    tim.prect->x = g_bg_rects[0].x + g_bg_page * 0xC0;
    tim.prect->y = g_bg_rects[0].y;
    LoadImage(tim.prect, tim.paddr);
    tim.crect->x = 0;
    tim.crect->y = g_bg_page + 0x1E2;
    LoadImage(tim.crect, tim.caddr);
    DrawSync(0);
}

char *g_bg_files[10] = {
    "TIM/TBG00.TIM", "TIM/TBG01.TIM", "TIM/TBG02.TIM", "TIM/TBG03.TIM", "TIM/TBG04.TIM",
    "TIM/TBG05.TIM", "TIM/TBG06.TIM", "TIM/TBG07.TIM", "TIM/TBG08.TIM", "TIM/TBG09.TIM",
};

RECT g_bg_rects[2] = { { 320, 256, 256, 240 }, { 576, 256, 64, 240 } };

s32 g_bg_page = 0;

s32 g_bg_dim = 0;

s32 g_bg_vs_fade = 0;
