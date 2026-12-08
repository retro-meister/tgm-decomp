#include "game.h"

typedef struct {
    u8 grade;
    char name[7];
    s32 score;
    u16 time;
    u8 unk_0E;
    u8 pad_0F[5];
} RankEntry;

typedef struct {
    RankEntry e[3];
} RankTable;

typedef struct {
    u8 pad_00[0xE];
    char name[6];
    u8 rank;
} NameEntry;

extern RankTable D_80170330;
extern RankTable D_80171198;

void func_800527B0(NameEntry *n, PlayerState *p) {
    RankTable tmp;
    s32 i;
    u8 pos;
    u32 bits;

    bits = n->rank & 7;
    if (bits) {
        tmp = D_80170330;
        for (i = 0, pos = bits >> 1; i < 3; i++) {
            if (i == pos) {
                D_80170330.e[i].grade = p->grade;
                strcpy(D_80170330.e[i].name, n->name);
                D_80170330.e[i].score = p->unk_58;
                D_80170330.e[i].time = p->unk_62;
                D_80170330.e[i].unk_0E = p->unk_35;
            } else if (i > pos) {
                D_80170330.e[i] = tmp.e[i - 1];
            } else {
                D_80170330.e[i] = tmp.e[i];
            }
        }
    }
    bits = n->rank & 0x70;
    if (bits) {
        tmp = D_80171198;
        for (i = 0, pos = bits >> 5; i < 3; i++) {
            if (i == pos) {
                D_80171198.e[i].grade = p->grade;
                strcpy(D_80171198.e[i].name, n->name);
                D_80171198.e[i].score = p->unk_58;
                D_80171198.e[i].time = p->unk_62;
                D_80171198.e[i].unk_0E = p->unk_35;
            } else if (i > pos) {
                D_80171198.e[i] = tmp.e[i - 1];
            } else {
                D_80171198.e[i] = tmp.e[i];
            }
        }
    }
}
