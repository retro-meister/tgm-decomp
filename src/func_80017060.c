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

extern s16 D_80072024[][4][3];

void func_80017060(s32 arg0, PrimHeader *hdr) {
    BarPrim *bar;
    FacePrim *face;
    s32 i;
    s32 j;

    bar = (BarPrim *)(hdr + 1);
    hdr->count = 8;
    hdr->type = 0x28;
    for (i = 8; i < 16; bar++, i++) {
        for (j = 0; j < 2; j++) {
            func_800588BC(&bar->prim[j]);
            func_8005881C(&bar->prim[j], 0);
        }
        bar->v[0].vx = D_80072024[i][0][0];
        bar->v[0].vy = D_80072024[i][0][1];
        bar->v[0].vz = D_80072024[i][0][2];
        bar->v[1].vx = D_80072024[i][1][0];
        bar->v[1].vy = D_80072024[i][1][1];
        bar->v[1].vz = D_80072024[i][1][2];
        bar->v[2].vx = D_80072024[i][2][0];
        bar->v[2].vy = D_80072024[i][2][1];
        bar->v[2].vz = D_80072024[i][2][2];
        bar->v[3].vx = D_80072024[i][3][0];
        bar->v[3].vy = D_80072024[i][3][1];
        bar->v[3].vz = D_80072024[i][3][2];
    }
    hdr = (PrimHeader *)bar;
    face = (FacePrim *)(hdr + 1);
    hdr->count = 8;
    hdr->type = 0x38;
    for (i = hdr->count; i != 0; i--, face++) {
        for (j = 0; j < 2; j++) {
            func_800588E4(&face->prim[j]);
            func_8005881C(&face->prim[j], 0);
        }
    }
    face->prim[0].tag = -1;
    face = (FacePrim *)(hdr + 1);
    for (i = hdr->count / 2; i != 0; i--) {
        for (j = 0; j < 2; j++) {
            face->prim[j].r0 = 0xFA;
            face->prim[j].g0 = 0xFA;
            face->prim[j].b0 = 0xFA;
            face->prim[j].r1 = 0x96;
            face->prim[j].g1 = 0x96;
            face->prim[j].b1 = 0x9B;
            face->prim[j].r2 = 0x82;
            face->prim[j].g2 = 0x82;
            face->prim[j].b2 = 0x87;
            face->prim[j].r3 = 0x64;
            face->prim[j].g3 = 0x64;
            face->prim[j].b3 = 0x69;
        }
        face++;
        for (j = 0; j < 2; j++) {
            face->prim[j].r0 = 0x96;
            face->prim[j].g0 = 0x96;
            face->prim[j].b0 = 0x96;
            face->prim[j].r1 = 0x5A;
            face->prim[j].g1 = 0x5A;
            face->prim[j].b1 = 0x5A;
            face->prim[j].r2 = 0x50;
            face->prim[j].g2 = 0x50;
            face->prim[j].b2 = 0x50;
            face->prim[j].r3 = 0x32;
            face->prim[j].g3 = 0x32;
            face->prim[j].b3 = 0x32;
        }
        face++;
    }
    face = (FacePrim *)(hdr + 1);
    face->v[0].vx = -70;
    face->v[0].vy = 14;
    face->v[0].vz = 5;
    face->v[1].vx = 70;
    face->v[1].vy = 14;
    face->v[1].vz = 5;
    face->v[2].vx = -80;
    face->v[2].vy = 4;
    face->v[2].vz = 5;
    face->v[3].vx = 80;
    face->v[3].vy = 4;
    face->v[3].vz = 5;
    face = (FacePrim *)(hdr + 1) + 1;
    face->v[0].vx = 70;
    face->v[0].vy = 14;
    face->v[0].vz = -5;
    face->v[1].vx = -70;
    face->v[1].vy = 14;
    face->v[1].vz = -5;
    face->v[2].vx = 80;
    face->v[2].vy = 4;
    face->v[2].vz = -5;
    face->v[3].vx = -80;
    face->v[3].vy = 4;
    face->v[3].vz = -5;
    face = (FacePrim *)(hdr + 1) + 2;
    face->v[0].vx = -80;
    face->v[0].vy = 304;
    face->v[0].vz = 5;
    face->v[1].vx = 80;
    face->v[1].vy = 304;
    face->v[1].vz = 5;
    face->v[2].vx = -70;
    face->v[2].vy = 294;
    face->v[2].vz = 5;
    face->v[3].vx = 70;
    face->v[3].vy = 294;
    face->v[3].vz = 5;
    face = (FacePrim *)(hdr + 1) + 3;
    face->v[0].vx = 80;
    face->v[0].vy = 304;
    face->v[0].vz = -5;
    face->v[1].vx = -80;
    face->v[1].vy = 304;
    face->v[1].vz = -5;
    face->v[2].vx = 70;
    face->v[2].vy = 294;
    face->v[2].vz = -5;
    face->v[3].vx = -70;
    face->v[3].vy = 294;
    face->v[3].vz = -5;
    face = (FacePrim *)(hdr + 1) + 4;
    face->v[0].vx = -80;
    face->v[0].vy = 304;
    face->v[0].vz = 5;
    face->v[1].vx = -70;
    face->v[1].vy = 294;
    face->v[1].vz = 5;
    face->v[2].vx = -80;
    face->v[2].vy = 4;
    face->v[2].vz = 5;
    face->v[3].vx = -70;
    face->v[3].vy = 14;
    face->v[3].vz = 5;
    face = (FacePrim *)(hdr + 1) + 5;
    face->v[0].vx = -70;
    face->v[0].vy = 294;
    face->v[0].vz = -5;
    face->v[1].vx = -80;
    face->v[1].vy = 304;
    face->v[1].vz = -5;
    face->v[2].vx = -70;
    face->v[2].vy = 14;
    face->v[2].vz = -5;
    face->v[3].vx = -80;
    face->v[3].vy = 4;
    face->v[3].vz = -5;
    face = (FacePrim *)(hdr + 1) + 6;
    face->v[0].vx = 70;
    face->v[0].vy = 294;
    face->v[0].vz = 5;
    face->v[1].vx = 80;
    face->v[1].vy = 304;
    face->v[1].vz = 5;
    face->v[2].vx = 70;
    face->v[2].vy = 14;
    face->v[2].vz = 5;
    face->v[3].vx = 80;
    face->v[3].vy = 4;
    face->v[3].vz = 5;
    face = (FacePrim *)(hdr + 1) + 7;
    face->v[0].vx = 80;
    face->v[0].vy = 304;
    face->v[0].vz = -5;
    face->v[1].vx = 70;
    face->v[1].vy = 294;
    face->v[1].vz = -5;
    face->v[2].vx = 80;
    face->v[2].vy = 4;
    face->v[2].vz = -5;
    face->v[3].vx = 70;
    face->v[3].vy = 14;
    face->v[3].vz = -5;
}
