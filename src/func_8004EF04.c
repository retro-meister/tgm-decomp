#include "game.h"

typedef struct {
    char name[0x12];
    s16 unk_12;
    s16 unk_14;
    s16 unk_16;
} TimLoadEntry;

extern TimLoadEntry D_800749F8[];

void func_8004FF24(void *buf, s16 a, s16 b, s16 c);

void func_8004EF04(void) {
    TimLoadEntry *p;
    RECT rect;

    p = D_800749F8;
    while (p->name[0] != 0) {
        if (func_8003F4F4((void *)0x801C9000, p->name) > 0) {
            func_8004FF24((void *)0x801C9000, p->unk_12, p->unk_14, p->unk_16);
        }
        p++;
    }

    rect.x = 0;
    rect.y = 0x1F8;
    rect.w = 0xB0;
    rect.h = 1;
    StoreImage(&rect, (u32 *)0x801DC000);
    rect.y++;
    LoadImage(&rect, (u32 *)0x801DC000);
    rect.y++;
    LoadImage(&rect, (u32 *)0x801DC000);
    rect.y++;
    LoadImage(&rect, (u32 *)0x801DC000);
    rect.y++;
    LoadImage(&rect, (u32 *)0x801DC000);
    rect.y++;
    LoadImage(&rect, (u32 *)0x801DC000);
}
