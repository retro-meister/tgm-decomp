#include "game.h"
#include "gtemac.h"
#include "psyq.h"

typedef struct {
    RECT disp;
    RECT screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad0, pad1;
} DISPENV;
typedef struct {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    u32 dr_env[16];
} DRAWENV;
typedef struct {
    DISPENV disp;
    DRAWENV draw;
    u32 ot[0x41A];
} DB;
#define DB_BUF ((DB *)0x801E8000)
extern DB *D_80179768;
void PadInit(s32);
void ResetGraph(s32);
void GsInitGraph(u16, u16, s32, s32, s32);
void GsInit3D(void);
void InitGeom(void);
void SetGeomOffset(s32, s32);
void SetGeomScreen(s32);
DRAWENV *SetDefDrawEnv(DRAWENV *, s32, s32, s32, s32);
DISPENV *SetDefDispEnv(DISPENV *, s32, s32, s32, s32);
void SetBackColor(s32, s32, s32);
void SetFarColor(s32, s32, s32);
void SetColorMatrix(MATRIX *);
void ClearOTagR(u32 *, s32);
typedef struct {
    s32 unk_00;
    u8 pad_04[0x28];
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    u8 pad_38[4];
    s32 unk_3C;
    s32 unk_40;
    s32 unk_44;
    s32 unk_48;
    s32 unk_4C;
    s32 unk_50;
    s32 unk_54;
    s32 unk_58;
} Unk80040E60;
typedef struct {
    u8 pad_00[0x0C];
    MATRIX mat;
    VECTOR scale;
    s16 pad_3C;
    s16 vpx;
    s16 pad_40;
    s16 vpy;
    s16 pad_44;
    s16 vpz;
    s16 pad_48;
    s16 vrx;
    s16 pad_4C;
    s16 vry;
    s16 pad_50;
    s16 vrz;
    s32 rz;
    u8 pad_58[0x04];
    MATRIX rot;
    SVECTOR ang;
} CameraView;
CameraView D_80170608;
MATRIX D_801859C0;
extern MATRIX D_80179788;
void func_8005EBEC(MATRIX *m, s32 angle);
s32 SquareRoot0(s32 x);
void MulMatrix(MATRIX *a, MATRIX *b);
void func_8005E92C(MATRIX *m, s32 x, s32 y, s32 z, s32 *ox, s32 *oy, s32 *oz);
void ScaleMatrixL(MATRIX *m, VECTOR *v);
s32 ratan2(s32 y, s32 x);
void RotMatrixYXZ(SVECTOR *r, MATRIX *m);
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
void GsSetRefViewLUnit(GsRVIEW2 *pv);
MATRIX D_80185828;
typedef struct {
    MATRIX m;
    MATRIX view;
    MATRIX save;
    u8 pad_60[0x28];
    SVECTOR rot;
} Camera;
void RotMatrixY(s32 angle, MATRIX *m);
u8 D_801C3A20;
u8 D_80185BD8;
void SetDispMask(s32 mask);
typedef struct {
    s32 v[5];
} WidthTable;
u16 D_801C5C10[4];
u16 D_80172358;
void VSync(s32);
void PutDispEnv(DISPENV *);
u16 D_80172374;

void func_80040EB4(CameraView *cam);

MATRIX D_800741FC = {
    { { 4096, 4096, 4096 }, { 4096, 4096, 4096 }, { 4096, 4096, 4096 } },
    0,
    { 0, 0, 0 },
};

void func_80040C68(s32 arg0, s32 arg1, s32 arg2) {
    MATRIX unused_mtx;
    RECT rect;
    s32 y;

    y = 0;
    if (arg1 != 480) {
        y = 240;
    }
    PadInit(0);
    ResetGraph(0);
    GsInitGraph(arg0, arg1, 0, 0, 0);
    GsInit3D();
    InitGeom();
    SetGeomOffset(arg0 / 2, arg1 / 2 + 8);
    SetGeomScreen(arg2);
    SetDefDrawEnv(&DB_BUF[0].draw, 0, 0, arg0, arg1);
    SetDefDispEnv(&DB_BUF[0].disp, 0, y, arg0, arg1);
    SetDefDrawEnv(&DB_BUF[1].draw, 0, y, arg0, arg1);
    SetDefDispEnv(&DB_BUF[1].disp, 0, 0, arg0, arg1);
    DB_BUF[0].draw.isbg = DB_BUF[1].draw.isbg = 1;
    DB_BUF[0].draw.dtd = DB_BUF[1].draw.dtd = 1;
    (&DB_BUF[0].draw)->r0 = 0;
    (&DB_BUF[0].draw)->g0 = 0;
    (&DB_BUF[0].draw)->b0 = 0;
    (&DB_BUF[1].draw)->r0 = 0;
    (&DB_BUF[1].draw)->g0 = 0;
    (&DB_BUF[1].draw)->b0 = 0;
    rect.x = 0;
    rect.y = 0;
    rect.w = 1024;
    rect.h = 512;
    ClearImage(&rect, 0, 0, 0);
    SetBackColor(128, 128, 128);
    SetFarColor(0, 0, 0);
    SetColorMatrix(&D_800741FC);
    ClearOTagR(DB_BUF[0].ot, 0x41A);
    ClearOTagR(DB_BUF[1].ot, 0x41A);
    D_80179770 = 0;
    D_80179768 = &DB_BUF[0];
}

void func_80040E60(Unk80040E60 *arg0) {
    arg0->unk_34 = 0x1000;
    arg0->unk_30 = 0x1000;
    arg0->unk_2C = 0x1000;
    arg0->unk_00 = 0;
    arg0->unk_48 = 0;
    arg0->unk_4C = 0;
    arg0->unk_50 = 0;
    arg0->unk_3C = 0;
    arg0->unk_40 = 0;
    arg0->unk_44 = 0;
    arg0->unk_54 = 0;
    arg0->unk_58 = 0x4000;
    func_80040EB4(arg0);
}

void func_80040EB4(CameraView *cam) {
    MATRIX m;
    MATRIX *mp;
    MATRIX *mat;
    s32 x;
    s32 y;
    s32 z;
    s32 len;
    s32 flat;
    s32 s;
    s32 c;
    s32 t;

    mat = &cam->mat;
    *mat = D_801859C0;
    func_8005EBEC(mat, -((cam->rz << 12) / 360));
    len = SquareRoot0((cam->vrx - cam->vpx) * (cam->vrx - cam->vpx) + (cam->vry - cam->vpy) * (cam->vry - cam->vpy) + (cam->vrz - cam->vpz) * (cam->vrz - cam->vpz));
    if (len != 0) {
        flat = cam->vpy - cam->vry;
        s = (flat << 12) / len;
        flat = SquareRoot0((cam->vrx - cam->vpx) * (cam->vrx - cam->vpx) + (cam->vrz - cam->vpz) * (cam->vrz - cam->vpz));
        c = (flat << 12) / len;
        mp = &m;
        *mp = D_80179788;
        mp->m[1][2] = s;
        mp->m[2][1] = -s;
        mp->m[1][1] = mp->m[2][2] = c;
        MulMatrix(mat, mp);
        if (flat != 0) {
            do { } while (0);
            len = flat;
            flat = cam->vrx - cam->vpx;
            s = flat << 12;
            flat = cam->vrz - cam->vpz;
            c = (flat << 12) / len;
            s /= len;
            *mp = D_80179788;
            mp->m[0][0] = mp->m[2][2] = c;
            mp->m[0][2] = t = -s;
            if (!len) t = 0;
            mp->m[2][0] = -t;
            MulMatrix(mat, mp);
        }
        func_8005E92C(mat, -cam->vpx, -cam->vpy, -cam->vpz, &x, &y, &z);
        cam->mat.t[0] = x;
        cam->mat.t[1] = y;
        cam->mat.t[2] = z;
        ScaleMatrixL(mat, &cam->scale);
        x = D_80170608.vrx - D_80170608.vpx;
        z = D_80170608.vrz - D_80170608.vpz;
        y = D_80170608.vry - D_80170608.vpy;
        cam->ang.vz = 0;
        cam->ang.vx = ratan2(-y, SquareRoot0(x * x + z * z)) & 0xFFF;
        cam->ang.vy = ratan2(x, z) & 0xFFF;
        RotMatrixYXZ(&cam->ang, &cam->rot);
    }
}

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
    GsSetRefViewLUnit(view);
    arg0->mat = D_80185828;
    dx = D_80170608.vrx - D_80170608.vpx;
    dz = D_80170608.vrz - D_80170608.vpz;
    dy = D_80170608.vry - D_80170608.vpy;
    arg0->ang.vz = 0;
    arg0->ang.vx = ratan2(-dy, SquareRoot0(dx * dx + dz * dz)) & 0xFFF;
    arg0->ang.vy = ratan2(dx, dz) & 0xFFF;
    RotMatrixYXZ(&arg0->ang, &arg0->rot);
}

void func_80041434(Camera *cam) {
    MATRIX m;
    SVECTOR v;
    VECTOR out;
    s16 one;
    s32 t;

    RotMatrixYXZ(&cam->rot, &cam->view);
    one = 0x1000;
    v.vx = v.vz = 0;
    v.vy = one;
    gte_SetRotMatrix(&cam->view);
    gte_ldv0(&v);
    gte_rtv0();
    gte_stlvnl(&out);
    cam->view.m[0][0] = out.vx;
    cam->view.m[0][1] = out.vy;
    cam->view.m[0][2] = out.vz;
    v.vx = (cam->rot.vx + 0x800) & 0xFFF;
    v.vy = cam->rot.vy & 0xFFF;
    v.vz = 0;
    RotMatrixYXZ(&v, &m);
    v.vx = v.vz = 0;
    v.vy = one;
    gte_SetRotMatrix(&m);
    gte_ldv0(&v);
    gte_rtv0();
    gte_stlvnl(&out);
    cam->view.m[1][0] = out.vx;
    cam->view.m[1][1] = out.vy;
    cam->view.m[1][2] = out.vz;
    cam->view.m[2][0] = cam->view.m[2][1] = cam->view.m[2][2] = 0;
    cam->save = cam->view;
    if (rcos(cam->rot.vx) != 0) {
        cam->m.m[0][0] = cam->m.m[1][1] = cam->m.m[2][2] = one;
        cam->m.m[1][0] = cam->m.m[0][1] = cam->m.m[1][2] = cam->m.m[2][0] = cam->m.m[2][1] = cam->m.m[0][2] = 0;
        RotMatrixY(-cam->rot.vy, &cam->m);
        m.m[0][1] = m.m[0][2] = m.m[1][0] = m.m[1][1] = m.m[1][2] = m.m[2][0] = 0;
        t = rsin(-cam->rot.vx);
        t = (t << 12) / rcos(-cam->rot.vx);
        m.m[0][0] = m.m[2][2] = one;
        m.m[2][1] = t;
        MulMatrix(&m, &cam->m);
        cam->m = m;
        RotMatrixY(cam->rot.vy, &cam->m);
    } else {
        cam->m.m[0][0] = cam->m.m[0][1] = cam->m.m[0][2] = cam->m.m[1][0] = cam->m.m[1][1] = cam->m.m[1][2] = cam->m.m[2][0] = cam->m.m[2][1] = cam->m.m[2][2] = 0;
    }
}

void func_80041744(void) {
    RECT rect;

    SetDispMask(0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 512;
    rect.h = 480;
    ClearImage(&rect, 0, 0, 0);
    ClearOTagR((u32 *)0x801E8070, 0x41A);
    ClearOTagR((u32 *)0x801E9148, 0x41A);
    D_801C3A20 = 0;
    D_80185BD8 = 0;
    SetDispMask(1);
}

void func_800417C8(void) {
    s32 x = 0;
    s32 y = 0;
    s32 wi = 1;
    s32 hi = 1;
    DISPENV disp;
    WidthTable w_tbl = { { 640, 512, 384, 320, 256 } };
    s32 h_tbl[2] = { 480, 240 };

    VSync(0);
    D_801C2128[0].u.p[0] = D_801C2128[1].u.p[0];
    do {
        if (D_801C2128[0].u.p[0] & 0x1000) {
            y -= 8;
        }
        if (D_801C2128[0].u.p[0] & 0x4000) {
            y += 8;
        }
        if (D_801C2128[0].u.p[0] & 0x8000) {
            x -= 8;
        }
        if (D_801C2128[0].u.p[0] & 0x2000) {
            x += 8;
        }
        if (D_801C2120[0] & 0x10) {
            wi = (wi + 1) % 5;
        }
        if (D_801C2120[0] & 0x40) {
            hi = (hi + 1) % 2;
        }
        x = (x < 0) ? 0 : ((x <= 1023 - w_tbl.v[wi]) ? x : 1023 - w_tbl.v[wi]);
        y = (y < 0) ? 0 : ((y <= 1023 - h_tbl[hi]) ? y : 1023 - h_tbl[hi]);
        SetDefDispEnv(&disp, x, y, w_tbl.v[wi], h_tbl[hi]);
        VSync(0);
        PutDispEnv(&disp);
    } while (D_801C5C10[3] & 0x2000);
    D_80172358 = 1;
}

s16 func_800419F0(void) {
    u32 x = D_80172374;

    if (x == 0) {
        x = 1;
    }
    x *= 176;
    x %= 32749;
    D_80172374 = x;
    return x;
}
