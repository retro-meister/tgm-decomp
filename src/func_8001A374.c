#include "common.h"

typedef struct {
    u8 pad_00[0x30];
    u32 flags;
} PlayerState;

s32 func_8001A374(PlayerState *p) {
    u32 flags = p->flags;

    if (flags & 0x00800000) {
        return 0;
    }
    if (flags & 0x01000000) {
        return 0;
    }
    if (flags & 0x08000000) {
        return 0;
    }
    if (flags & 0x10000000) {
        return 0;
    }
    if (flags & 0x20000000) {
        return 0;
    }
    if (flags & 0x40000000) {
        return 0;
    }
    return 1;
}
