#include "game.h"

typedef struct {
    char name[0x18];
    u32 offset;
    s32 size;
} RomEntry;

typedef struct {
    s32 bank;
    u32 *ptr;
    s32 size;
    s32 saved0;
    s32 saved2;
    s32 saved3;
} RomReader;

void func_8006D70C(s32 arg0, s32 arg1);
s32 func_8006D7B0(s32 arg0);

extern RomReader D_8013C768;
extern RomEntry D_80172820[0x200];

s32 func_8003F5AC(char *arg0) {
    s32 i;
    RomEntry *entry;

    D_8013C768.saved0 = func_8006D7B0(0);
    func_8006D70C(0, (D_8013C768.saved0 & ~0xF0) | 0x20);
    D_8013C768.saved2 = func_8006D7B0(2);
    func_8006D70C(2, (D_8013C768.saved2 & ~0x2FF) | 0x267);
    D_8013C768.saved3 = func_8006D7B0(3);
    func_8006D70C(3, (D_8013C768.saved3 & ~0x2FF) | 0x267);

    entry = D_80172820;
    for (i = 0; i < 0x200; entry++, i++) {
        if (entry->name[0] == 0) {
            break;
        }
        if (strcmp(entry->name, arg0) == 0) {
            D_8013C768.bank = (entry->offset - 0x1F400000) >> 22;
            if ((s32)entry->offset < 0x5FB80000) {
                D_8013C768.ptr = (u32 *)((entry->offset & 0x3FFFFF) + 0x1F400000);
            } else {
                D_8013C768.ptr = (u32 *)entry->offset;
            }
            D_8013C768.size = entry->size;
            *(u16 *)0x1FB00000 = D_8013C768.bank;
            return 0;
        }
    }
    return -1;
}
