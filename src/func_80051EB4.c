#include "game.h"

typedef struct {
    u8 grade;
    u8 pad_01[7];
    u32 time;
    u8 pad_0C[8];
} RankEntry;

extern RankEntry D_80170330[3];
extern RankEntry D_80171198[3];
extern u8 D_8007A108[3];
extern u8 D_8007A10B[3];

u8 func_80051EB4(PlayerState *p) {
    u8 flags;
    s32 i;
    RankEntry *e;
    u8 *f;
    u32 grade;

    flags = 0;
    for (i = 0, grade = p->grade, f = D_8007A108, e = D_80170330; i < 3; f++, i++, e++) {
        if (e->grade < grade) {
            flags |= *f;
            break;
        }
        if (grade == e->grade && p->unk_58 < e->time) {
            flags |= *f;
            break;
        }
    }
    for (i = 0, grade = p->grade, f = D_8007A10B, e = D_80171198; i < 3; f++, i++, e++) {
        if (e->grade < grade) {
            flags |= *f;
            break;
        }
        if (grade == e->grade && p->unk_58 < e->time) {
            flags |= *f;
            break;
        }
    }
    return flags;
}
