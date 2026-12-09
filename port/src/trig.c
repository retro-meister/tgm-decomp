/* Arika's inverse sine and cosine, hand-written assembly in the original
 * (func_80051ABC and func_80051B5C, build/split/asm/game_041abc.s).
 *
 * Both take a 4.12 fixed-point value and return an angle in 4096ths of a
 * turn, found by a binary search over rsin/rcos: start at 0x200 with a step
 * of 0x200, halve the step every round, and move towards the input until
 * the table value matches it or the step runs out, which keeps the result
 * within 0 to 0x3FF (a quarter turn). Inputs beyond 1.0 are clamped. A
 * negative input gives -asin(-x), and 0x800 - acos(-x) for the cosine.
 *
 * In the original each move sits in a branch delay slot, so it also runs
 * once with a step of 0 when the search ends; that changes nothing. */
#include "common.h"

int rsin(int a);
int rcos(int a);

static s32 Search(s32 x, int (*table)(int), int rising) {
    s32 angle = 0x200;
    s32 step = 0x200;

    if (x > 0x1000) {
        x = 0x1000;
    }
    for (;;) {
        s32 d = x - table(angle);
        if (d == 0) {
            break;
        }
        step >>= 1;
        if ((d > 0) == rising) {
            angle += step;
        } else {
            angle -= step;
        }
        if (step <= 0) {
            break;
        }
    }
    return angle;
}

s16 func_80051ABC(s32 x) {
    if (x < 0) {
        return -Search(-x, rsin, 1);
    }
    return Search(x, rsin, 1);
}

s16 func_80051B5C(s32 x) {
    if (x < 0) {
        return 0x800 - Search(-x, rcos, 0);
    }
    return Search(x, rcos, 0);
}
