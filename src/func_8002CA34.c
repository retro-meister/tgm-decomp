#include "game.h"

extern char D_8006E8CC[];

void func_8004AC00(s32 x, s32 y, char *str, s32 color);
void func_8004AD28(s32 x, s32 y, char *str, s32 color);
void func_80060C3C(MATRIX *m);
void func_80060CCC(MATRIX *m);
void func_80060F6C(SVECTOR *v0, VECTOR *v1, s32 *flag);
void func_8006138C(SVECTOR *r, MATRIX *m);

void func_8002CA34(void) {
    SVECTOR rot;
    SVECTOR pos;
    VECTOR out;
    MATRIX mat;
    s32 flag;
    s32 i;

    switch (D_801711D4->state[3]) {
    case 0:
        D_801711D4->state[3]++;
        break;
    case 1:
        out.vx = 0;
        out.vy = 0;
        out.vz = -0x3C;
        rot.vz = 0;
        rot.vy = 0;
        rot.vx = 0;
        mat.t[2] = 0;
        mat.t[1] = 0;
        mat.t[0] = 0;
        sprintf((char *)0x1F800000, D_8006E8CC, (u16)out.vx, (u16)out.vy, (u16)out.vz);
        func_8004AC00(0x20, 0x30, (char *)0x1F800000, 0);
        pos.vy = 0x18;
        pos.vx = 0;
        pos.vz = -0x38;
        for (i = 0; i < 8; i++) {
            rot.vz = i * 0x200;
            func_8006138C(&rot, &mat);
            func_80060C3C(&mat);
            func_80060CCC(&mat);
            func_80060F6C(&pos, &out, &flag);
            sprintf((char *)0x1F800000, D_8006E8CC, (u16)out.vx, (u16)out.vy, (u16)out.vz);
            func_8004AD28(0x20, 0x40 + i * 8, (char *)0x1F800000, 0);
        }
        pos.vy = 0x38;
        pos.vx = 0;
        pos.vz = -0x18;
        for (i = 0; i < 8; i++) {
            rot.vz = i * 0x200;
            func_8006138C(&rot, &mat);
            func_80060C3C(&mat);
            func_80060CCC(&mat);
            func_80060F6C(&pos, &out, &flag);
            sprintf((char *)0x1F800000, D_8006E8CC, (u16)out.vx, (u16)out.vy, (u16)out.vz);
            func_8004AD28(0xB8, 0x40 + i * 8, (char *)0x1F800000, 0);
        }
        pos.vy = 0x4E;
        pos.vx = 0;
        pos.vz = 0x9C;
        for (i = 0; i < 8; i++) {
            rot.vz = i * 0x200;
            func_8006138C(&rot, &mat);
            func_80060C3C(&mat);
            func_80060CCC(&mat);
            func_80060F6C(&pos, &out, &flag);
            sprintf((char *)0x1F800000, D_8006E8CC, (u16)out.vx, (u16)out.vy, (u16)out.vz);
            func_8004AD28(0x150, 0x40 + i * 8, (char *)0x1F800000, 0);
        }
        break;
    }
    if (((D_801C2128[0] & 0x900) == 0x900) || ((D_801C2128[1] & 0x900) == 0x900)) {
        D_801711D4->state[0]--;
        for (i = 1; i < 7; i++) {
            D_801711D4->state[i] = 0;
        }
    }
}
