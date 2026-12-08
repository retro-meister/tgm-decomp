#include "game.h"

typedef struct Channel {
    u8 active;
    u8 pad_01[0x40F];
    struct Channel *prev;
    struct Channel *next;
} Channel;

extern s16 D_801C42C4;
extern Channel *D_801722F8;
extern Channel *D_801C0060;
extern Channel D_801C42D0[6];

Channel *func_8004ED18(void) {
    s32 i;
    Channel *p;
    Channel *tail;

    if (D_801C42C4 != 0) {
        p = D_801C42D0;
        for (i = 0; i < 6; i++, p++) {
            if (p->active == 0) {
                D_801C42C4--;
                if (D_801722F8 == NULL) {
                    D_801C0060 = p;
                    D_801722F8 = p;
                    p->next = NULL;
                    p->prev = NULL;
                } else {
                    tail = D_801C0060;
                    D_801C0060 = p;
                    p->next = tail->next;
                    tail->next = p;
                    p->prev = tail;
                }
                return p;
            }
        }
    }
    return NULL;
}
