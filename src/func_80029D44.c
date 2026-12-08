#include "game.h"

typedef struct {
    s16 px;
    s16 py;
    s16 cx;
    s16 cy;
} TimPos;

s32 func_8005BCBC(u32 *addr);
TIM_IMAGE *func_8005BCCC(TIM_IMAGE *img);
s32 func_80059098(s32 mode);

void func_80029D44(u32 *addr, TimPos *pos) {
    TIM_IMAGE img;

    func_8005BCBC(addr);
    func_8005BCCC(&img);
    img.prect->x = pos->px;
    img.prect->y = pos->py;
    LoadImage(img.prect, img.paddr);
    img.crect->x = pos->cx;
    img.crect->y = pos->cy;
    LoadImage(img.crect, img.caddr);
    func_80059098(0);
}
