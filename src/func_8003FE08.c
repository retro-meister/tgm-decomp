#include "game.h"

s32 func_80055CEC(char *name, s32 mode);
s32 func_80055CFC(s32 fd, void *buf, s32 size);
s32 func_80055D0C(s32 fd);

extern char D_8006F880[];

s32 func_8003FE08(void *arg0) {
    s32 fd;
    u32 i;
    s32 j;
    u16 *p16;
    u8 *p8;
    u16 sum16;
    u16 sum8;
    u16 *out;

    p16 = (u16 *)arg0;
    p8 = (u8 *)arg0;
    sum16 = 0;
    sum8 = 0;
    out = (u16 *)0x1F800100;
    fd = func_80055CEC((char *)0x1F800000, 0x200);
    if (fd == -1) {
        return 1;
    }
    func_80055CFC(fd, arg0, 0x80000);
    func_80055D0C(fd);
    for (i = 0; i < 0x40000; i++) {
        sum16 += *p16++;
    }
    for (j = 0; j < 0x80000; j++) {
        sum8 += *p8++;
    }
    fd = func_80055CEC((char *)0x1F800080, 0x200);
    if (fd == -1) {
        return 1;
    }
    sprintf((char *)0x1F800100, D_8006F880, sum16, sum8);
    func_80055CFC(fd, (void *)0x1F800100, 0x18);
    func_80055D0C(fd);
    out[0] = sum16;
    out[1] = sum8;
    return 0;
}
