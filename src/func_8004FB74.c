#include "common.h"

void func_8004FB74(char *buf, s32 value, s32 bits) {
    while (--bits >= 0) {
        if ((value >> bits) & 1) {
            *buf = 'O';
        } else {
            *buf = '-';
        }
        buf++;
    }
    *buf = 0;
}
