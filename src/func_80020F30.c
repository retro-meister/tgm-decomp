#include "common.h"

typedef struct {
    u8 pad_00[0x460];
    u8 unk_460[1][8];
} Unk80172394;

typedef struct {
    u8 pad_00[6];
    u8 unk_06;
} Unk801C0068;

extern Unk80172394 D_80172394;
extern Unk801C0068 D_801C0068;
extern u32 D_80176968;
extern u32 D_80176F10;
extern u8 *D_80179768;
extern s32 D_80179770;

void func_80022D74(s32 arg0);
void func_8005018C(void *a, void *b);

void func_80020F30(void) {
    Unk80172394 *p = &D_80172394;
    Unk801C0068 *s = &D_801C0068;

    if (s->unk_06 == 0) {
        if (!(D_80176968 & 0x80000)) {
            if (s) {
                func_80022D74(0);
            } else {
                func_80022D74(0);
            }
        }
        if (!(D_80176F10 & 0x80000)) {
            func_80022D74(1);
        }
        func_8005018C(D_80179768 + 0x70, p->unk_460[D_80179770]);
    }
}
