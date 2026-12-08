#include "common.h"

typedef struct {
    u8 pad[0xBC];
    s16 board[22][12];
} BoardState;

s32 func_8001A040(BoardState *arg0) {
    s32 i;
    s32 j;

    for (i = 1; i < 21; i++) {
        for (j = 1; j < 11; j++) {
            if (arg0->board[i][j] != 0) {
                return 0;
            }
        }
    }
    return 1;
}
