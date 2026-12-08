#include "game.h"

typedef struct {
    u8 pad_00[0x18];
    s32 unk_18[2];
} SceneScroll;

extern SceneScroll D_80172300;
extern s16 D_80172320;
extern s16 D_80172322;
extern u8 D_801C006B;

void func_80031010(s32 arg0);
void func_80031210(s32 x, s32 y, s32 z);
void func_80031250(s32 x, s32 y, s32 z);
void func_80031384(void *arg);
void func_8006038C(MATRIX *a, MATRIX *b, MATRIX *c);

#define SCRATCH_ROT ((SVECTOR *)0x1F800020)

void func_80015BCC(PlayerState *p) {
    SVECTOR *rot = SCRATCH_ROT;

    func_80031010(0);
    if (D_801C006B != 0) {
        func_80031210(-0xAF, 0, 0);
    } else if (D_801C1208 & 0x8000) {
        if (p->flags & 0x10000000) {
            func_80031210(D_80172300.unk_18[p->unk_34] >> 12, 0x134, 0);
        } else {
            func_80031210(D_80172300.unk_18[p->unk_34] >> 12, 0, 0);
        }
    } else if (!(D_801C1208 & 0x108)) {
        if (p->flags & 0x10000000) {
            func_80031210(0, 0x134, 0);
        } else {
            func_80031210(0, 0, 0);
        }
    } else {
        switch (p->unk_34) {
        case 0:
            if (p->flags & 0x10000000) {
                func_80031210(-0xAF, D_80172320 + 0x134, 0);
            } else {
                func_80031210(-0xAF, D_80172320, 0);
            }
            break;
        case 1:
            if (p->flags & 0x10000000) {
                func_80031210(0xAF, D_80172322 + 0x134, 0);
            } else {
                func_80031210(0xAF, D_80172322, 0);
            }
            break;
        }
    }
    func_80031210(p->unk_90[0], p->unk_90[1], p->unk_90[2]);
    func_80031384(p->unk_88);
    func_80031210(p->unk_80[0], p->unk_80[1], p->unk_80[2]);
    rot->vx = p->unk_78[0];
    rot->vy = p->unk_78[1];
    rot->vz = p->unk_78[2];
    if (p->flags & 0x10000000) {
        rot->vz += 0x800;
    }
    func_80031384(rot);
    func_80031250(p->unk_5A4, p->unk_5A6, 100);
    func_8006038C(D_801C2150, D_801C1218, (MATRIX *)p);
}
