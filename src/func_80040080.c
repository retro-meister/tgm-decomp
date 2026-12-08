#include "game.h"

typedef struct {
    u8 pos[4];
    u32 size;
    char name[16];
} CdlFILE;

typedef struct {
    s16 state;
    u8 pad_02[6];
    void *dst;
    u8 pad_0C[4];
    char *filename;
    s32 fd;
    CdlFILE file;
} FileLoader;

char *func_80055F5C(char *dst, char *src);
s32 func_80069A50(u8 com, u8 *param, u8 *result);
CdlFILE *func_8006B794(CdlFILE *fp, char *name);
s32 func_8006C6B4(s32 sectors, void *buf, s32 mode);
s32 func_8006C7B4(s32 mode, u8 *result);

extern char D_800741B4[];
extern u8 D_8013C758;

void func_80040080(FileLoader *arg0) {
    if (arg0->state == 0) {
        return;
    }
    switch (arg0->state) {
    case 0:
        break;
    case 1:
        strcpy((char *)0x1F800000, D_800741B4);
        func_80055F5C((char *)0x1F800000, arg0->filename);
        if (func_8006B794(&arg0->file, (char *)0x1F800000) != 0) {
            D_8013C758 = 0x80;
            func_80069A50(0xE, &D_8013C758, 0);
            func_80069A50(2, arg0->file.pos, 0);
            arg0->state = 2;
            break;
        }
        arg0->state = 3;
        break;
    case 2:
        func_8006C6B4((arg0->file.size + 0x7FF) >> 11, arg0->dst, D_8013C758);
        func_8006C7B4(0, 0);
        arg0->state = 3;
        break;
    case 3:
        arg0->state = 0;
        break;
    }
}
