#include "game.h"
#include "gtemac.h"
#include "psyq.h"

void PadInit(s32);
void InitGeom(void);
void SetColorMatrix(MATRIX *);
typedef struct {
    s32 unused_00;
    u8 pad_04[0x28];
    s32 scale_x;
    s32 scale_y;
    s32 scale_z;
    u8 pad_38[4];
    s32 vpx;
    s32 vpy;
    s32 vpz;
    s32 vrx;
    s32 vry;
    s32 vrz;
    s32 rz;
    s32 unused_58;
} CameraViewSetup;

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

CameraView g_camera_view;
MATRIX GsIDMATRIX2;
extern MATRIX GsIDMATRIX;
typedef struct {
    u8 pad_00[0x0C];
    MATRIX mat;
    u8 pad_2C[0x30];
    MATRIX rot;
    SVECTOR ang;
} RefViewCamera;

MATRIX GsWSMATRIX;
typedef struct {
    MATRIX m;
    MATRIX view;
    MATRIX save;
    u8 pad_60[0x28];
    SVECTOR rot;
} Camera;

u8 g_display_unused_a;
u8 g_display_unused_b;
typedef struct {
    s32 v[5];
} WidthTable;

u16 g_debug_pads[4];
u16 g_vblank_count;
u16 g_lcg_seed;

void CameraView_Update(CameraView *cam);

MATRIX g_default_color_matrix = {
    { { 4096, 4096, 4096 }, { 4096, 4096, 4096 }, { 4096, 4096, 4096 } },
    0,
    { 0, 0, 0 },
};

void Display_Init(s32 width, s32 height, s32 proj) {
    MATRIX unused_mtx;
    RECT rect;
    s32 y;

    y = 0;
    if (height != 480) {
        y = 240;
    }
    PadInit(0);
    ResetGraph(0);
    GsInitGraph(width, height, 0, 0, 0);
    GsInit3D();
    InitGeom();
    SetGeomOffset(width / 2, height / 2 + 8);
    SetGeomScreen(proj);
    SetDefDrawEnv(&DB_BUF[0].draw, 0, 0, width, height);
    SetDefDispEnv(&DB_BUF[0].disp, 0, y, width, height);
    SetDefDrawEnv(&DB_BUF[1].draw, 0, y, width, height);
    SetDefDispEnv(&DB_BUF[1].disp, 0, 0, width, height);
    DB_BUF[0].draw.isbg = DB_BUF[1].draw.isbg = 1;
    DB_BUF[0].draw.dtd = DB_BUF[1].draw.dtd = 1;
    setRGB0(&DB_BUF[0].draw, 0, 0, 0);
    setRGB0(&DB_BUF[1].draw, 0, 0, 0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 1024;
    rect.h = 512;
    ClearImage(&rect, 0, 0, 0);
    SetBackColor(128, 128, 128);
    SetFarColor(0, 0, 0);
    SetColorMatrix(&g_default_color_matrix);
    ClearOTagR(DB_BUF[0].ot, 0x41A);
    ClearOTagR(DB_BUF[1].ot, 0x41A);
    g_db_index = 0;
    g_db = &DB_BUF[0];
}

void CameraView_Init(CameraViewSetup *cam) {
    cam->scale_z = 0x1000;
    cam->scale_y = 0x1000;
    cam->scale_x = 0x1000;
    cam->unused_00 = 0;
    cam->vrx = 0;
    cam->vry = 0;
    cam->vrz = 0;
    cam->vpx = 0;
    cam->vpy = 0;
    cam->vpz = 0;
    cam->rz = 0;
    cam->unused_58 = 0x4000;
    CameraView_Update(cam);
}

void CameraView_Update(CameraView *cam) {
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
    *mat = GsIDMATRIX2;
    gte_rotate_z_matrix(mat, -((cam->rz << 12) / 360));
    len = SquareRoot0((cam->vrx - cam->vpx) * (cam->vrx - cam->vpx) + (cam->vry - cam->vpy) * (cam->vry - cam->vpy) +
                      (cam->vrz - cam->vpz) * (cam->vrz - cam->vpz));
    if (len != 0) {
        flat = cam->vpy - cam->vry;
        s = (flat << 12) / len;
        flat = SquareRoot0((cam->vrx - cam->vpx) * (cam->vrx - cam->vpx) +
                           (cam->vrz - cam->vpz) * (cam->vrz - cam->vpz));
        c = (flat << 12) / len;
        mp = &m;
        *mp = GsIDMATRIX;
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
            *mp = GsIDMATRIX;
            mp->m[0][0] = mp->m[2][2] = c;
            mp->m[0][2] = t = -s;
            if (!len) {
                t = 0;
            }
            mp->m[2][0] = -t;
            MulMatrix(mat, mp);
        }
        gte_apply_matrixl(mat, -cam->vpx, -cam->vpy, -cam->vpz, &x, &y, &z);
        cam->mat.t[0] = x;
        cam->mat.t[1] = y;
        cam->mat.t[2] = z;
        ScaleMatrixL(mat, &cam->scale);
        x = g_camera_view.vrx - g_camera_view.vpx;
        z = g_camera_view.vrz - g_camera_view.vpz;
        y = g_camera_view.vry - g_camera_view.vpy;
        cam->ang.vz = 0;
        cam->ang.vx = ratan2(-y, SquareRoot0(x * x + z * z)) & 0xFFF;
        cam->ang.vy = ratan2(x, z) & 0xFFF;
        RotMatrixYXZ(&cam->ang, &cam->rot);
    }
}

void Camera_SetRefView(RefViewCamera *cam) {
    GsRVIEW2 *view;
    s32 dx;
    s32 dy;
    s32 dz;

    view = (GsRVIEW2 *)HW_PTR(0x1F800000);
    view->super = 0;
    view->rz = 0;
    view->vpx = g_camera_view.vpx;
    view->vpy = g_camera_view.vpy;
    view->vpz = g_camera_view.vpz;
    view->vrx = g_camera_view.vrx;
    view->vry = g_camera_view.vry;
    view->vrz = g_camera_view.vrz;
    GsSetRefView2L(view);
    cam->mat = GsWSMATRIX;
    dx = g_camera_view.vrx - g_camera_view.vpx;
    dz = g_camera_view.vrz - g_camera_view.vpz;
    dy = g_camera_view.vry - g_camera_view.vpy;
    cam->ang.vz = 0;
    cam->ang.vx = ratan2(-dy, SquareRoot0(dx * dx + dz * dz)) & 0xFFF;
    cam->ang.vy = ratan2(dx, dz) & 0xFFF;
    RotMatrixYXZ(&cam->ang, &cam->rot);
}

void Camera_BuildBillboard(Camera *cam) {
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
        cam->m.m[0][0] = cam->m.m[0][1] = cam->m.m[0][2] = cam->m.m[1][0] = cam->m.m[1][1] =
            cam->m.m[1][2] = cam->m.m[2][0] = cam->m.m[2][1] = cam->m.m[2][2] = 0;
    }
}

void Display_Clear(void) {
    RECT rect;

    SetDispMask(0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 512;
    rect.h = 480;
    ClearImage(&rect, 0, 0, 0);
    ClearOTagR(DB_BUF[0].ot, 0x41A);
    ClearOTagR(DB_BUF[1].ot, 0x41A);
    g_display_unused_a = 0;
    g_display_unused_b = 0;
    SetDispMask(1);
}

void Debug_VramViewer(void) {
    s32 x = 0;
    s32 y = 0;
    s32 wi = 1;
    s32 hi = 1;
    DISPENV disp;
    WidthTable w_tbl = { { 640, 512, 384, 320, 256 } };
    s32 h_tbl[2] = { 480, 240 };

    VSync(0);
    g_pad_history[0].u.p[0] = g_pad_history[1].u.p[0];
    do {
        if (g_pad_history[0].u.p[0] & 0x1000) {
            y -= 8;
        }
        if (g_pad_history[0].u.p[0] & 0x4000) {
            y += 8;
        }
        if (g_pad_history[0].u.p[0] & 0x8000) {
            x -= 8;
        }
        if (g_pad_history[0].u.p[0] & 0x2000) {
            x += 8;
        }
        if (g_pad_pressed[0] & 0x10) {
            wi = (wi + 1) % 5;
        }
        if (g_pad_pressed[0] & 0x40) {
            hi = (hi + 1) % 2;
        }
        x = (x < 0) ? 0 : ((x <= 1023 - w_tbl.v[wi]) ? x : 1023 - w_tbl.v[wi]);
        y = (y < 0) ? 0 : ((y <= 1023 - h_tbl[hi]) ? y : 1023 - h_tbl[hi]);
        SetDefDispEnv(&disp, x, y, w_tbl.v[wi], h_tbl[hi]);
        VSync(0);
        PutDispEnv(&disp);
    } while (g_debug_pads[3] & 0x2000);
    g_vblank_count = 1;
}

s16 Rng_NextLcg(void) {
    u32 x = g_lcg_seed;

    if (x == 0) {
        x = 1;
    }
    x *= 176;
    x %= 32749;
    g_lcg_seed = x;
    return x;
}
