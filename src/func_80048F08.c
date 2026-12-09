#include "game.h"

typedef struct ItemNode {
    u8 unk_00;
    u8 unk_01;
    u8 pad_02[0x40A];
    PlayerState *player;
    u8 pad_410[0x04];
    struct ItemNode *next;
} ItemNode;

typedef struct {
    SPRT sprt[2][6];
    DR_TPAGE tpage[2];
} ItemQueuePrims;

extern s32 D_80074824[][2];
extern s32 D_800748D4[2];
extern ItemQueuePrims D_8013DA48[2];
extern u8 *D_80179768;

s32 func_80049F64(u8 arg0);
void func_8005018C(u8 *ot, void *prim);

void func_80048F08(ItemNode *node) {
    u8 cnt[2];
    u8 kind[2];
    u8 slot[2];
    u8 *ot;
    ItemQueuePrims *prims;
    u8 type;
    u8 i;
    u8 drawn;
    ItemNode *cur;
    u8 side;
    SPRT *s;
    PlayerState *p;
    s32 k;

    cnt[1] = 0;
    cnt[0] = 0;
    kind[1] = 0;
    kind[0] = 0;
    slot[1] = 0;
    slot[0] = 0;
    ot = D_80179768 + 0x188;
    prims = &D_8013DA48[D_80179770];
    type = side = func_80049F64(node->unk_01);
    if (type != 0) {
        drawn = 0;
        p = node->player;
        cnt[p->unk_34]++;
        kind[p->unk_34] = type;
        cur = node->next;
        for (i = 0; i < 5 && cur != NULL; i++) {
            node = cur;
            cur = cur->next;
            side = func_80049F64(node->unk_01);
            type = side;
            if (type != 0) {
                p = node->player;
                side = p->unk_34;
                cnt[p->unk_34]++;
                kind[p->unk_34] = type;
                side ^= type - 1;
                if (!(cnt[0] == 1 && cnt[1] == 1 && kind[0] == kind[1])) {
                    if (!(cnt[p->unk_34] == 1 && p->unk_AB == node->unk_01)) {
                        slot[side]++;
                        s = &prims->sprt[side][i];
                        k = node->unk_01;
                        if (k != 0) {
                            s->u0 = D_80074824[k - 1][0];
                            s->v0 = D_80074824[k - 1][1];
                            s->x0 = D_800748D4[side];
                            s->y0 = 0x64 - (slot[side] - 1) * 0x14;
                            func_8005018C(ot, s);
                            drawn = 1;
                        }
                    }
                }
            }
        }
        if (drawn != 0) {
            func_8005018C(ot, &prims->tpage[drawn]);
        }
    }
}
