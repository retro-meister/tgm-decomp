#include "game.h"

typedef struct {
    POLY_F4 prim[2];
    u8 pad_30[0x04];
    SVECTOR v[4];
    u8 pad_54[0x08];
} BarPrim;

typedef struct {
    POLY_G4 prim[2];
    u8 pad_48[0x04];
    SVECTOR v[4];
    u8 pad_6C[0x20];
} FacePrim;

typedef struct {
    s16 count;
    s16 type;
} PrimHeader;

extern u8 *D_80179768;
extern s32 D_80179770;

s32 func_80049EE4(void);
s32 func_80049F24(PlayerState *p);
void func_80050BD0(void *obj, void *ot, s32 idx);

void func_800174B8(PlayerState *p, PrimHeader *model) {
    PrimHeader *hdr;
    BarPrim *bar;
    FacePrim *face;
    s32 mode;
    s32 i;
    s32 j;
    s32 c;
    POLY_G4 *pp;

    mode = func_80049EE4() != 0;
    if (func_80049F24(p->other) != 0) {
        mode = 2;
    }
    if (p->unk_AB == 0xF || p->unk_AB == 0x11) {
        mode = 3;
    }
    hdr = model;
    bar = (BarPrim *)(hdr + 1);
    hdr->count = 8;
    hdr->type = 0x28;
    for (i = 8; i < 16; bar++, i++) {
    }
    hdr = (PrimHeader *)bar;
    face = (FacePrim *)(hdr + 1);
    hdr->count = 8;
    hdr->type = 0x38;
    for (i = hdr->count / 2; i != 0; i--) {
        for (j = 0; j < 2; j++) {
            pp = &face->prim[j];
            switch (mode) {
            case 0:
                    c = pp->r0; c += (0xFA - c) >> 1; pp->r0 = c;
                    c = pp->g0; c += (0xFA - c) >> 1; pp->g0 = c;
                    c = pp->b0; c += (0xFA - c) >> 1; pp->b0 = c;
                    c = pp->r1; c += (0x96 - c) >> 1; pp->r1 = c;
                    c = pp->g1; c += (0x96 - c) >> 1; pp->g1 = c;
                    c = pp->b1; c += (0x9B - c) >> 1; pp->b1 = c;
                    c = pp->r2; c += (0x82 - c) >> 1; pp->r2 = c;
                    c = pp->g2; c += (0x82 - c) >> 1; pp->g2 = c;
                    c = pp->b2; c += (0x87 - c) >> 1; pp->b2 = c;
                    c = pp->r3; c += (0x64 - c) >> 1; pp->r3 = c;
                    c = pp->g3; c += (0x64 - c) >> 1; pp->g3 = c;
                    c = pp->b3; c += (0x69 - c) >> 1; pp->b3 = c;
                break;
            case 1:
                    pp->r0 = 0x7D;
                    pp->g0 = 0x7D;
                    pp->b0 = 0xFA;
                    pp->r1 = 0x4B;
                    pp->g1 = 0x4B;
                    pp->b1 = 0x9B;
                    pp->r2 = 0x41;
                    pp->g2 = 0x41;
                    pp->b2 = 0x87;
                    pp->r3 = 0x32;
                    pp->g3 = 0x32;
                    pp->b3 = 0x69;
                break;
            case 2:
                    pp->r0 = 0xFA;
                    pp->g0 = 0x7D;
                    pp->b0 = 0x7D;
                    pp->r1 = 0x96;
                    pp->g1 = 0x4B;
                    pp->b1 = 0x4D;
                    pp->r2 = 0x82;
                    pp->g2 = 0x41;
                    pp->b2 = 0x43;
                    pp->r3 = 0x64;
                    pp->g3 = 0x32;
                    pp->b3 = 0x34;
                break;
            case 3:
                    pp->r0 = 0x7D;
                    pp->g0 = 0xFA;
                    pp->b0 = 0x7D;
                    pp->r1 = 0x4B;
                    pp->g1 = 0x96;
                    pp->b1 = 0x4D;
                    pp->r2 = 0x41;
                    pp->g2 = 0x82;
                    pp->b2 = 0x43;
                    pp->r3 = 0x32;
                    pp->g3 = 0x64;
                    pp->b3 = 0x34;
                break;
            }
        }
        face++;
        for (j = 0; j < 2; j++) {
            pp = &face->prim[j];
            switch (mode) {
            case 0:
                    c = pp->r0; c += (0x96 - c) >> 1; pp->r0 = c;
                    c = pp->g0; c += (0x96 - c) >> 1; pp->g0 = c;
                    c = pp->b0; c += (0x96 - c) >> 1; pp->b0 = c;
                    c = pp->r1; c += (0x5A - c) >> 1; pp->r1 = c;
                    c = pp->g1; c += (0x5A - c) >> 1; pp->g1 = c;
                    c = pp->b1; c += (0x5A - c) >> 1; pp->b1 = c;
                    c = pp->r2; c += (0x50 - c) >> 1; pp->r2 = c;
                    c = pp->g2; c += (0x50 - c) >> 1; pp->g2 = c;
                    c = pp->b2; c += (0x50 - c) >> 1; pp->b2 = c;
                    c = pp->r3; c += (0x32 - c) >> 1; pp->r3 = c;
                    c = pp->g3; c += (0x32 - c) >> 1; pp->g3 = c;
                    c = pp->b3; c += (0x32 - c) >> 1; pp->b3 = c;
                break;
            case 1:
                    pp->r0 = 0x4B;
                    pp->g0 = 0x4B;
                    pp->b0 = 0x96;
                    pp->r1 = 0x2D;
                    pp->g1 = 0x2D;
                    pp->b1 = 0x5A;
                    pp->r2 = 0x28;
                    pp->g2 = 0x28;
                    pp->b2 = 0x50;
                    pp->r3 = 0x19;
                    pp->g3 = 0x19;
                    pp->b3 = 0x32;
                break;
            case 2:
                    pp->r0 = 0x96;
                    pp->g0 = 0x4B;
                    pp->b0 = 0x4B;
                    pp->r1 = 0x5A;
                    pp->g1 = 0x2D;
                    pp->b1 = 0x2D;
                    pp->r2 = 0x50;
                    pp->g2 = 0x28;
                    pp->b2 = 0x28;
                    pp->r3 = 0x32;
                    pp->g3 = 0x19;
                    pp->b3 = 0x19;
                break;
            case 3:
                    pp->r0 = 0x4B;
                    pp->g0 = 0x96;
                    pp->b0 = 0x4B;
                    pp->r1 = 0x2D;
                    pp->g1 = 0x5A;
                    pp->b1 = 0x2D;
                    pp->r2 = 0x28;
                    pp->g2 = 0x50;
                    pp->b2 = 0x28;
                    pp->r3 = 0x19;
                    pp->g3 = 0x32;
                    pp->b3 = 0x19;
                break;
            }
        }
        face++;
    }
    func_80050BD0(model, D_80179768 + 0x80, D_80179770);
}
