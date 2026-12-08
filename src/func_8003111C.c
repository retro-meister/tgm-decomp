#include "game.h"

typedef struct {
    s16 unk_00;
    s16 sp;
    MATRIX stack[1];
} MatrixStack;

extern MatrixStack *D_80185848;

void func_8003111C(void) {
    s32 *src = (s32 *)(&D_80185848->stack[D_80185848->sp] - 1);
    s32 *dst = (s32 *)D_801C1218;
    s32 i;

    for (i = 8; i != 0; i--) {
        *dst++ = *src++;
    }
    D_80185848->sp--;
}
