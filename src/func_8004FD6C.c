#include "game.h"

typedef struct {
    u32 data[0x233];
} PoolEntry;

extern PoolEntry D_80185BE0[0x6A];
extern PoolEntry **D_80176890;
extern PoolEntry *D_80179760[];
extern s16 D_801795AC;

void func_8004FD6C(void) {
    s32 i;
    u32 j;
    PoolEntry *p;
    u32 *q;

    for (i = 0; i < 0x6A; i++) {
        p = &D_80185BE0[i];
        q = p->data;
        for (j = 0; j < 0x233; j++) {
            *q++ = 0;
        }
    }
    p = &D_80185BE0[0x69];
    D_80176890 = D_80179760;
    for (i = 0; i < 0x6A; i++) {
        *--D_80176890 = p--;
    }
    D_801795AC = 0x6A;
}
