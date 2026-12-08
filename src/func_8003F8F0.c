#include "game.h"

void func_8005BCBC(u32 *addr);
void func_8005BCCC(TIM_IMAGE *tim);
void func_80059098(s32 mode);

void func_8003F8F0(u32 *addr, s32 id) {
    TIM_IMAGE tim;

    func_8005BCBC(addr);
    func_8005BCCC(&tim);
    func_80059098(0);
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
    func_80059098(0);
}
