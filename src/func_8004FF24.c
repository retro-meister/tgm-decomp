#include "game.h"

typedef struct {
    u32 id;
    u32 flags;
    u32 clut_size;
    u16 clut_x;
    u16 clut_y;
    u16 clut_w;
    u16 clut_h;
    u16 clut_data[1];
} TimHeader;

typedef struct {
    u32 size;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u16 data[1];
} TimPixel;

void func_8004F2E4(u32 index, s16 x, void *data, s32 w);
u16 func_8005747C(void *data, s32 mode, s32 abr, s32 x, s32 y, s32 w, s32 h);
void func_80059098(s32 mode);

u16 func_8004FF24(TimHeader *tim, s16 x, s16 y, u16 clut) {
    u16 tpage;
    u32 flags;
    s32 mode;
    s32 clut_size;
    TimPixel *pix;

    flags = tim->flags;
    clut_size = tim->clut_size;
    mode = flags & 3;
    pix = (TimPixel *)((u8 *)tim + (clut_size + 8));
    if (flags & 8) {
        switch (mode) {
        case 0:
            func_8004F2E4(clut, 0, tim->clut_data, (clut_size - 12) / 2);
            tpage = func_8005747C(pix->data, 0, 0, x, y, pix->w * 4, pix->h);
            break;
        case 1:
            func_8004F2E4(clut, 0, tim->clut_data, (clut_size - 12) / 2);
            tpage = func_8005747C(pix->data, 1, 0, x, y, pix->w * 2, pix->h);
            break;
        case 2:
        case 3:
            tpage = func_8005747C(pix->data, mode, 0, x, y, pix->w, pix->h);
            break;
        }
    }
    func_80059098(0);
    return tpage;
}
