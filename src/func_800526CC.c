#include "game.h"

typedef struct {
    u8 pad_00[0x0E];
    char name[6];
} NameEntry;

extern char *D_8007A2A8;
extern char *D_8007A2AC[];
extern char D_80070604[];

s32 func_8005610C(const char *a, const char *b, s32 n);

void func_800526CC(NameEntry *e) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (e->name[i] == 'y') {
            e->name[i] = 0;
            break;
        }
        if (e->name[i] == '_') {
            e->name[i] = ' ';
        }
    }
    for (i = 0; func_8005610C(D_8007A2AC[i], D_80070604, 3) != 0; i++) {
        if (func_8005610C(D_8007A2AC[i], e->name, 3) == 0) {
            strcpy(e->name, D_8007A2A8);
            break;
        }
    }
    if (strlen(e->name) == 0) {
        strcpy(e->name, D_8007A2A8);
    }
}
