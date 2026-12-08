#include "game.h"

typedef struct {
    u8 pad_00[0x3E];
    s16 vpx;
    s16 unk_40;
    s16 vpy;
    s16 unk_44;
    s16 vpz;
    s16 unk_48;
    s16 vrx;
    s16 unk_4C;
    s16 vry;
    s16 unk_50;
    s16 vrz;
} Unk80170608;

typedef struct {
    s32 vpx;
    s32 vpy;
    s32 vpz;
    s32 vrx;
    s32 vry;
    s32 vrz;
    s32 rz;
    void *super;
} GsRVIEW2;

typedef struct {
    u8 pad_00[0x0C];
    MATRIX mat;
    u8 pad_2C[0x30];
    MATRIX rot;
    SVECTOR ang;
} Camera412E0;

void func_8005EDCC(GsRVIEW2 *pv);
s32 func_8005FE4C(s32 x);
void func_8006161C(SVECTOR *r, MATRIX *m);
s32 func_8006201C(s32 y, s32 x);

extern Unk80170608 D_80170608;
extern MATRIX D_80185828;

void func_800412E0(Camera412E0 *arg0) {
    GsRVIEW2 *view;
    s32 dx;
    s32 dy;
    s32 dz;

    view = (GsRVIEW2 *)0x1F800000;
    view->super = 0;
    view->rz = 0;
    view->vpx = D_80170608.vpx;
    view->vpy = D_80170608.vpy;
    view->vpz = D_80170608.vpz;
    view->vrx = D_80170608.vrx;
    view->vry = D_80170608.vry;
    view->vrz = D_80170608.vrz;
    func_8005EDCC(view);
    arg0->mat = D_80185828;
    dx = D_80170608.vrx - D_80170608.vpx;
    dz = D_80170608.vrz - D_80170608.vpz;
    dy = D_80170608.vry - D_80170608.vpy;
    arg0->ang.vz = 0;
    arg0->ang.vx = func_8006201C(-dy, func_8005FE4C(dx * dx + dz * dz)) & 0xFFF;
    arg0->ang.vy = func_8006201C(dx, dz) & 0xFFF;
    func_8006161C(&arg0->ang, &arg0->rot);
}
