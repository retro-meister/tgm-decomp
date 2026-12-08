#include "game.h"

typedef struct {
    SPRT_8 unk_0000[128];
    SPRT_8 unk_0800[768];
    SPRT unk_3800[512];
} TextBuf;

extern u32 *D_80179768;
extern TextBuf D_801797B0[2];
extern DR_TPAGE D_80172808[2];
extern DR_TPAGE D_80177488[2];
extern DR_TPAGE D_80179370[2];
extern u16 D_801C3958[2];
extern u16 D_801C5BB4[2];
extern u16 D_801C5C9C[2];

void func_8005018C(u32 *ot, void *prim);

void func_8004A710(void) {
    s32 n;
    SPRT_8 *sp8;
    SPRT *sp;
    u32 *ot1;
    u32 *ot2;

    sp8 = D_801797B0[D_80179770].unk_0000;
    n = D_801C3958[D_80179770];
    ot1 = &D_80179768[0x420];
    ot2 = &D_80179768[0x1F];
    while (n-- > 0) {
        func_8005018C(ot1, sp8++);
    }
    func_8005018C(ot1, &D_80172808[D_80179770]);

    n = D_801C5BB4[D_80179770];
    sp8 = D_801797B0[D_80179770].unk_0800;
    while (n-- > 0) {
        func_8005018C(ot2, sp8++);
    }
    func_8005018C(ot2, &D_80177488[D_80179770]);

    n = D_801C5C9C[D_80179770];
    sp = D_801797B0[D_80179770].unk_3800;
    while (n-- > 0) {
        func_8005018C(ot2, sp++);
    }
    func_8005018C(ot2, &D_80179370[D_80179770]);

    D_801C3958[D_80179770] = 0;
    D_801C5BB4[D_80179770] = 0;
    D_801C5C9C[D_80179770] = 0;
}
