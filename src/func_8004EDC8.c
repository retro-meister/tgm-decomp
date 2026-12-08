#include "game.h"

typedef struct Channel {
    union {
        struct {
            u8 active;
            u8 type;
            u8 unk_02;
            u8 unk_03;
        } s;
        u32 raw;
    } hdr;
    u8 pad_04[4];
    s32 unk_08;
    u8 work[0x400];
    u8 pad_40C[4];
    struct Channel *prev;
    struct Channel *next;
} Channel;

typedef void (*ChannelFunc)(Channel *);

extern ChannelFunc D_800749A8[];
extern Channel *D_801722F8;
extern Channel *D_801C0060;
extern u16 D_801C42C4;

void func_80048F08(Channel *node);
void func_80055EEC(void *dst, s32 val, s32 len);

void func_8004EDC8(void) {
    Channel *node;
    u8 type;

    if (D_801722F8 == NULL) {
        return;
    }

    node = D_801722F8;
    do {
        if (node->hdr.s.active == 1) {
            type = node->hdr.s.type;
            if (type > 0 && type < 20) {
                D_800749A8[type](node);
            } else {
                node->hdr.s.active = 2;
            }
        } else {
            if (node->prev == NULL) {
                D_801722F8 = node->next;
            } else {
                node->prev->next = node->next;
            }
            if (node->next == NULL) {
                D_801C0060 = node->prev;
            } else {
                node->next->prev = node->prev;
            }
            node->hdr.raw = 0;
            node->unk_08 = 0;
            func_80055EEC(node->work, 0, 0x400);
            D_801C42C4++;
        }
        node = node->next;
    } while (node != NULL);

    if (D_801722F8 != NULL) {
        func_80048F08(D_801722F8);
    }
}
