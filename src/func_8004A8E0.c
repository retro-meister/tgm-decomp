#include "game.h"

typedef struct {
    SPRT_8 unk_0000[128];
    SPRT_8 unk_0800[768];
    SPRT unk_3800[512];
} TextBuf;

extern TextBuf D_801797B0[2];
extern DR_TPAGE D_80172808[2];
extern DR_TPAGE D_80177488[2];
extern DR_TPAGE D_80179370[2];
extern u16 D_801C3958[2];
extern u16 D_801C5BB4[2];
extern u16 D_801C5C9C[2];
extern u16 D_801C3994;
extern u16 D_801859F8[16];
extern u16 D_801C3960[16];

u16 func_80058678(s32 x, s32 y);
void func_8005890C(SPRT_8 *p);
void func_80058844(void *p, s32 abe);
void func_80058A40(DR_TPAGE *p, s32 dfe, s32 dtd, u16 tpage);

void func_8004A8E0(void) {
    s32 i;
    SPRT_8 *p0;
    SPRT_8 *p1;
    SPRT *s0;
    SPRT *s1;

    D_801C5C9C[0] = D_801C5C9C[1] = 0;
    D_801C5BB4[0] = D_801C5BB4[1] = 0;
    D_801C3958[0] = D_801C3958[1] = 0;
    D_801C3994 = 15;
    for (i = 0; i < 16; i++) {
        D_801859F8[i] = func_80058678(0x3E0, i);
    }
    for (i = 0; i < 16; i++) {
        if (i == 8 || i == 15) {
            D_801C3960[i] = func_80058678(0x3E0, i == 8 ? 16 : 17);
        } else {
            D_801C3960[i] = func_80058678(0x3E0, i);
        }
    }
    p0 = D_801797B0[0].unk_0000;
    p1 = D_801797B0[1].unk_0000;
    for (i = 0; i < 128; i++, p0++, p1++) {
        func_8005890C(p0);
        func_8005890C(p1);
        func_80058844(p0, 1);
        func_80058844(p1, 1);
        p0->r0 = p0->g0 = p0->b0 = p1->r0 = p1->g0 = p1->b0 = 0x80;
    }
    func_80058A40(&D_80172808[0], 0, 1, D_801C3994);
    func_80058A40(&D_80172808[1], 0, 1, D_801C3994);
    p0 = D_801797B0[0].unk_0800;
    p1 = D_801797B0[1].unk_0800;
    for (i = 0; i < 768; i++, p0++, p1++) {
        func_8005890C(p0);
        func_8005890C(p1);
        func_80058844(p0, 1);
        func_80058844(p1, 1);
        p0->r0 = p0->g0 = p0->b0 = p1->r0 = p1->g0 = p1->b0 = 0x80;
    }
    func_80058A40(&D_80177488[0], 0, 1, D_801C3994);
    func_80058A40(&D_80177488[1], 0, 1, D_801C3994);
    s0 = D_801797B0[0].unk_3800;
    s1 = D_801797B0[1].unk_3800;
    for (i = 0; i < 512; i++, s0++, s1++) {
        func_80058934(s0);
        func_80058934(s1);
        func_80058844(s0, 1);
        func_80058844(s1, 1);
        s0->w = s0->h = s1->w = s1->h = 12;
        s0->r0 = s0->g0 = s0->b0 = s1->r0 = s1->g0 = s1->b0 = 0x80;
    }
    func_80058A40(&D_80179370[0], 0, 1, D_801C3994);
    func_80058A40(&D_80179370[1], 0, 1, D_801C3994);
}
