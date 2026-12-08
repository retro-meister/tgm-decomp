#include "game.h"

typedef struct {
    u8 pad_00[0x11];
    u8 bgm_level;
} SceneBgm;

typedef struct {
    u8 pad_00[0x13];
    u8 unk_13;
} Unk594;

extern SceneBgm D_80172300;

void func_8003EDF4(s16 arg0);

void func_8001AF84(void) {
    s32 level = 0;
    PlayerState *p1 = &D_80176938[0];
    PlayerState *p2 = &D_80176938[1];
    s32 max;
    s32 sound;

    if (D_801C1208 & 0x200) {
        if (p1->flags & 0x100000) {
            level = 50;
        }
        if (p1->unk_25 > 112 && ((Unk594 *)p1->unk_594)->unk_13 != 0) {
            level = 40;
        }
        if (p1->unk_25 > 114) {
            level = 30;
        }
    }
    if (D_801C1208 & 0x400) {
        if (p2->flags & 0x100000) {
            level = 50;
        }
        if (p2->unk_25 > 112 && ((Unk594 *)p2->unk_594)->unk_13 != 0) {
            level = 40;
        }
        if (p2->unk_25 > 114) {
            level = 30;
        }
    }
    if (level != 0) {
        if (D_80172300.bgm_level < level) {
            D_80172300.bgm_level = level;
            switch (level) {
            case 50:
                sound = 0x423;
                break;
            case 40:
                sound = 0x410;
                break;
            case 30:
            default:
                sound = 0x412;
                break;
            }
            func_8003EDF4(sound);
        }
    } else if ((p1->flags & 1) || (p2->flags & 1)) {
        if (p1->unk_62 < p2->unk_62) {
            max = p2->unk_62;
        } else {
            max = p1->unk_62;
        }
        if (max < 495) {
            level = 0;
        }
        if (max >= 490 && max < 500) {
            level = 10;
        }
        if (max >= 500) {
            level = 20;
        }
        if (D_80172300.bgm_level != level && (D_80172300.bgm_level < level || D_80172300.bgm_level > 20)) {
            D_80172300.bgm_level = level;
            switch (level) {
            case 0:
            default:
                sound = 0x421;
                break;
            case 20:
                sound = 0x422;
                break;
            case 10:
                sound = 0x1200;
                break;
            }
            func_8003EDF4(sound);
        }
    }
}
