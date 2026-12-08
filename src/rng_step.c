#include "common.h"

s32 rng_step(s32 *seed, s32 advance) {
    s32 val = *seed;
    val *= 0x41C64E6D;
    val += 12345;
    if (advance != 0) {
        *seed = val;
    }
    return (val >> 10) & 0x7FFF;
}
