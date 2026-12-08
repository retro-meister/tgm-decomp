#include "game.h"

typedef struct {
    SPRT small[64];
    SPRT big[32];
} TextPrims;

typedef struct {
    SPRT a[10];
    SPRT b[10];
    SPRT c;
    SPRT d[2];
    DR_TPAGE tpage0;
    DR_TPAGE tpage1;
    DR_TPAGE tpage2;
} Panel;

extern u8 *D_80179768;
extern u16 D_8012B050[2];
extern u16 D_8012B054[2];
extern Panel D_8012B058[2];
extern TextPrims D_801C1220[2];

void func_8005018C(u8 *ot, void *prim);

void func_800283A8(void) {
    SPRT *p;
    s32 n;
    u8 *ot;

    p = D_801C1220[D_80179770].small;
    n = D_8012B050[D_80179770];
    ot = D_80179768 + 0x180;
    while (n-- > 0) {
        func_8005018C(ot, p++);
    }
    func_8005018C(ot, &D_8012B058[D_80179770].tpage0);
    n = D_8012B054[D_80179770];
    p = D_801C1220[D_80179770].big;
    while (n-- > 0) {
        func_8005018C(ot, p++);
    }
    func_8005018C(ot, &D_8012B058[D_80179770].tpage1);
    D_8012B054[D_80179770] = 0;
    D_8012B050[D_80179770] = 0;
}
