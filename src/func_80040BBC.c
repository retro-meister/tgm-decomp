#include "game.h"

extern RECT D_800741E0;
extern s32 D_800741F0;

void func_8005BCBC(void);
void func_8005BCCC(TIM_IMAGE *tim);
void func_80059098(s32 mode);

void func_80040BBC(void) {
    TIM_IMAGE tim;

    func_8005BCBC();
    func_8005BCCC(&tim);
    tim.prect->x = D_800741E0.x + D_800741F0 * 0xC0;
    tim.prect->y = D_800741E0.y;
    LoadImage(tim.prect, tim.paddr);
    tim.crect->x = 0;
    tim.crect->y = D_800741F0 + 0x1E2;
    LoadImage(tim.crect, tim.caddr);
    func_80059098(0);
}
