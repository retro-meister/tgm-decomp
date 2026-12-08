#include "game.h"

typedef struct {
    char name[0x18];
    s32 offset;
    s32 size;
} RomEntry;

typedef struct {
    s16 state;
    u8 pad_02[6];
    void *dst;
    u8 pad_0C[4];
    char *filename;
    u8 pad_14[0x1C];
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
    s32 unk_40;
    s32 unk_44;
} FileLoader;

void func_8006D70C(s32 arg0, s32 arg1);
s32 func_8006D7B0(s32 arg0);

extern RomEntry D_80172820[0x200];

s32 func_800401FC(FileLoader *arg0) {
    s32 i;
    RomEntry *entry;

    arg0->unk_3C = func_8006D7B0(0);
    func_8006D70C(0, (arg0->unk_3C & ~0xF0) | 0x20);
    arg0->unk_40 = func_8006D7B0(2);
    func_8006D70C(2, (arg0->unk_40 & ~0x2FF) | 0x267);
    arg0->unk_44 = func_8006D7B0(3);
    func_8006D70C(3, (arg0->unk_44 & ~0x2FF) | 0x267);

    entry = D_80172820;
    for (i = 0; i < 0x200; i++, entry++) {
        if (entry->name[0] == 0) {
            break;
        }
        if (strcmp(entry->name, arg0->filename) == 0) {
            arg0->unk_30 = 0;
            arg0->unk_34 = entry->offset;
            *(u16 *)0x1FB00000 = arg0->unk_30;
            arg0->unk_38 = entry->size;
            return 0;
        }
    }
    return -1;
}
