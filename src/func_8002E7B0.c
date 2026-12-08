#include "game.h"

extern char D_8006EE1C[];
extern s32 D_8007272C[];

void func_8002E7B0(void) {
    s32 i;
    u8 *p;
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + 0x1F000000);
        sprintf((char *)0x1F800100, D_8006EE1C, *p);
        func_8004AD28(i * 24 + 16, 0x20, (char *)0x1F800100, 0);
    }
    *(u16 *)0x1FB00000 = 0;
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + 0x1F400000);
        sprintf((char *)0x1F800100, D_8006EE1C, *p);
        func_8004AD28(i * 24 + 16, 0x30, (char *)0x1F800100, 0);
    }
    *(u16 *)0x1FB00000 = 0;
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + 0x1F400000);
        sprintf((char *)0x1F800100, D_8006EE1C, *p);
        func_8004AD28(i * 24 + 16, 0x40, (char *)0x1F800100, 0);
    }
    *(u16 *)0x1FB00000 = 2;
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + 0x1F400000);
        sprintf((char *)0x1F800100, D_8006EE1C, *p);
        func_8004AD28(i * 24 + 16, 0x50, (char *)0x1F800100, 0);
    }
    *(u16 *)0x1FB00000 = 3;
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + 0x1F400000);
        sprintf((char *)0x1F800100, D_8006EE1C, *p);
        func_8004AD28(i * 24 + 16, 0x60, (char *)0x1F800100, 0);
    }
    *(u16 *)0x1FB00000 = 4;
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + 0x1F400000);
        sprintf((char *)0x1F800100, D_8006EE1C, *p);
        func_8004AD28(i * 24 + 16, 0x70, (char *)0x1F800100, 0);
    }
    *(u16 *)0x1FB00000 = 5;
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + 0x1F400000);
        sprintf((char *)0x1F800100, D_8006EE1C, *p);
        func_8004AD28(i * 24 + 16, 0x80, (char *)0x1F800100, 0);
    }
    *(u16 *)0x1FB00000 = 6;
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + 0x1F400000);
        sprintf((char *)0x1F800100, D_8006EE1C, *p);
        func_8004AD28(i * 24 + 16, 0x90, (char *)0x1F800100, 0);
    }
    *(u16 *)0x1FB00000 = 7;
    for (i = 0; i < 4; i++) {
        p = (u8 *)(D_8007272C[i] + 0x1F400000);
        sprintf((char *)0x1F800100, D_8006EE1C, *p);
        func_8004AD28(i * 24 + 16, 0xA0, (char *)0x1F800100, 0);
    }
    D_8017688C = 1;
}
