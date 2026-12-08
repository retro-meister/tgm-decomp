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
            switch (mode) {
            case 0:
                    face->prim[j].r0 += (0xFA - face->prim[j].r0) >> 1;
                    face->prim[j].g0 += (0xFA - face->prim[j].g0) >> 1;
                    face->prim[j].b0 += (0xFA - face->prim[j].b0) >> 1;
                    face->prim[j].r1 += (0x96 - face->prim[j].r1) >> 1;
                    face->prim[j].g1 += (0x96 - face->prim[j].g1) >> 1;
                    face->prim[j].b1 += (0x9B - face->prim[j].b1) >> 1;
                    face->prim[j].r2 += (0x82 - face->prim[j].r2) >> 1;
                    face->prim[j].g2 += (0x82 - face->prim[j].g2) >> 1;
                    face->prim[j].b2 += (0x87 - face->prim[j].b2) >> 1;
                    face->prim[j].r3 += (0x64 - face->prim[j].r3) >> 1;
                    face->prim[j].g3 += (0x64 - face->prim[j].g3) >> 1;
                    face->prim[j].b3 += (0x69 - face->prim[j].b3) >> 1;
                break;
            case 1:
                    face->prim[j].r0 = 0x7D;
                    face->prim[j].g0 = 0x7D;
                    face->prim[j].b0 = 0xFA;
                    face->prim[j].r1 = 0x4B;
                    face->prim[j].g1 = 0x4B;
                    face->prim[j].b1 = 0x9B;
                    face->prim[j].r2 = 0x41;
                    face->prim[j].g2 = 0x41;
                    face->prim[j].b2 = 0x87;
                    face->prim[j].r3 = 0x32;
                    face->prim[j].g3 = 0x32;
                    face->prim[j].b3 = 0x69;
                break;
            case 2:
                    face->prim[j].r0 = 0xFA;
                    face->prim[j].g0 = 0x7D;
                    face->prim[j].b0 = 0x7D;
                    face->prim[j].r1 = 0x96;
                    face->prim[j].g1 = 0x4B;
                    face->prim[j].b1 = 0x4D;
                    face->prim[j].r2 = 0x82;
                    face->prim[j].g2 = 0x41;
                    face->prim[j].b2 = 0x43;
                    face->prim[j].r3 = 0x64;
                    face->prim[j].g3 = 0x32;
                    face->prim[j].b3 = 0x34;
                break;
            case 3:
                    face->prim[j].r0 = 0x7D;
                    face->prim[j].g0 = 0xFA;
                    face->prim[j].b0 = 0x7D;
                    face->prim[j].r1 = 0x4B;
                    face->prim[j].g1 = 0x96;
                    face->prim[j].b1 = 0x4D;
                    face->prim[j].r2 = 0x41;
                    face->prim[j].g2 = 0x82;
                    face->prim[j].b2 = 0x43;
                    face->prim[j].r3 = 0x32;
                    face->prim[j].g3 = 0x64;
                    face->prim[j].b3 = 0x34;
                break;
            }
        }
        face++;
        for (j = 0; j < 2; j++) {
            switch (mode) {
            case 0:
                    face->prim[j].r0 += (0x96 - face->prim[j].r0) >> 1;
                    face->prim[j].g0 += (0x96 - face->prim[j].g0) >> 1;
                    face->prim[j].b0 += (0x96 - face->prim[j].b0) >> 1;
                    face->prim[j].r1 += (0x5A - face->prim[j].r1) >> 1;
                    face->prim[j].g1 += (0x5A - face->prim[j].g1) >> 1;
                    face->prim[j].b1 += (0x5A - face->prim[j].b1) >> 1;
                    face->prim[j].r2 += (0x50 - face->prim[j].r2) >> 1;
                    face->prim[j].g2 += (0x50 - face->prim[j].g2) >> 1;
                    face->prim[j].b2 += (0x50 - face->prim[j].b2) >> 1;
                    face->prim[j].r3 += (0x32 - face->prim[j].r3) >> 1;
                    face->prim[j].g3 += (0x32 - face->prim[j].g3) >> 1;
                    face->prim[j].b3 += (0x32 - face->prim[j].b3) >> 1;
                break;
            case 1:
                    face->prim[j].r0 = 0x4B;
                    face->prim[j].g0 = 0x4B;
                    face->prim[j].b0 = 0x96;
                    face->prim[j].r1 = 0x2D;
                    face->prim[j].g1 = 0x2D;
                    face->prim[j].b1 = 0x5A;
                    face->prim[j].r2 = 0x28;
                    face->prim[j].g2 = 0x28;
                    face->prim[j].b2 = 0x50;
                    face->prim[j].r3 = 0x19;
                    face->prim[j].g3 = 0x19;
                    face->prim[j].b3 = 0x32;
                break;
            case 2:
                    face->prim[j].r0 = 0x96;
                    face->prim[j].g0 = 0x4B;
                    face->prim[j].b0 = 0x4B;
                    face->prim[j].r1 = 0x5A;
                    face->prim[j].g1 = 0x2D;
                    face->prim[j].b1 = 0x2D;
                    face->prim[j].r2 = 0x50;
                    face->prim[j].g2 = 0x28;
                    face->prim[j].b2 = 0x28;
                    face->prim[j].r3 = 0x32;
                    face->prim[j].g3 = 0x19;
                    face->prim[j].b3 = 0x19;
                break;
            case 3:
                    face->prim[j].r0 = 0x4B;
                    face->prim[j].g0 = 0x96;
                    face->prim[j].b0 = 0x4B;
                    face->prim[j].r1 = 0x2D;
                    face->prim[j].g1 = 0x5A;
                    face->prim[j].b1 = 0x2D;
                    face->prim[j].r2 = 0x28;
                    face->prim[j].g2 = 0x50;
                    face->prim[j].b2 = 0x28;
                    face->prim[j].r3 = 0x19;
                    face->prim[j].g3 = 0x32;
                    face->prim[j].b3 = 0x19;
                break;
            }
        }
        face++;
    }
    func_80050BD0(model, D_80179768 + 0x80, D_80179770);
}
