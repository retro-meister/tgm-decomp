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
void func_8006228C(s32);
void func_80058D1C(s32);
void func_8005DC4C(u16, u16, s32, s32, s32);
void func_8005E33C(void);
void func_8005FDC4(void);
void func_80060D2C(s32, s32);
void func_80060D4C(s32);
DRAWENV *func_8005762C(DRAWENV *, s32, s32, s32, s32);
DISPENV *func_800576E0(DISPENV *, s32, s32, s32, s32);
void func_80060CEC(s32, s32, s32);
void func_80060D0C(s32, s32, s32);
void func_80060C9C(MATRIX *);
void func_80059584(u32 *, s32);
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
extern CameraView D_80170608;
extern MATRIX D_801859C0;
extern MATRIX D_80179788;
void func_8005EBEC(MATRIX *m, s32 angle);
s32 func_8005FE4C(s32 x);
void func_800608DC(MATRIX *a, MATRIX *b);
void func_8005E92C(MATRIX *m, s32 x, s32 y, s32 z, s32 *ox, s32 *oy, s32 *oz);
void func_8006079C(MATRIX *m, VECTOR *v);
s32 func_8006201C(s32 y, s32 x);
void func_8006161C(SVECTOR *r, MATRIX *m);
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
extern MATRIX D_80185828;
typedef struct {
    MATRIX m;
    MATRIX view;
    MATRIX save;
    u8 pad_60[0x28];
    SVECTOR rot;
} Camera;
void func_80061CDC(s32 angle, MATRIX *m);
extern u8 D_801C3A20;
extern u8 D_80185BD8;
void func_80059000(s32 mask);
typedef struct {
    union {
        u32 raw;
        u16 p[2];
    } u;
    u32 pad;
} PadSlot;
typedef struct {
    s32 v[5];
} WidthTable;
extern u16 D_801C5C10[4];
extern u16 D_80172358;
void func_8006289C(s32);
void func_800598C8(DISPENV *);
extern u16 D_80172374;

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
    func_8006228C(0);
    func_80058D1C(0);
    func_8005DC4C(arg0, arg1, 0, 0, 0);
    func_8005E33C();
    func_8005FDC4();
    func_80060D2C(arg0 / 2, arg1 / 2 + 8);
    func_80060D4C(arg2);
    func_8005762C(&DB_BUF[0].draw, 0, 0, arg0, arg1);
    func_800576E0(&DB_BUF[0].disp, 0, y, arg0, arg1);
    func_8005762C(&DB_BUF[1].draw, 0, y, arg0, arg1);
    func_800576E0(&DB_BUF[1].disp, 0, 0, arg0, arg1);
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
    func_80060CEC(128, 128, 128);
    func_80060D0C(0, 0, 0);
    func_80060C9C(&D_800741FC);
    func_80059584(DB_BUF[0].ot, 0x41A);
    func_80059584(DB_BUF[1].ot, 0x41A);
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
    len = func_8005FE4C((cam->vrx - cam->vpx) * (cam->vrx - cam->vpx) + (cam->vry - cam->vpy) * (cam->vry - cam->vpy) + (cam->vrz - cam->vpz) * (cam->vrz - cam->vpz));
    if (len != 0) {
        flat = cam->vpy - cam->vry;
        s = (flat << 12) / len;
        flat = func_8005FE4C((cam->vrx - cam->vpx) * (cam->vrx - cam->vpx) + (cam->vrz - cam->vpz) * (cam->vrz - cam->vpz));
        c = (flat << 12) / len;
        mp = &m;
        *mp = D_80179788;
        mp->m[1][2] = s;
        mp->m[2][1] = -s;
        mp->m[1][1] = mp->m[2][2] = c;
        func_800608DC(mat, mp);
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
            func_800608DC(mat, mp);
        }
        func_8005E92C(mat, -cam->vpx, -cam->vpy, -cam->vpz, &x, &y, &z);
        cam->mat.t[0] = x;
        cam->mat.t[1] = y;
        cam->mat.t[2] = z;
        func_8006079C(mat, &cam->scale);
        x = D_80170608.vrx - D_80170608.vpx;
        z = D_80170608.vrz - D_80170608.vpz;
        y = D_80170608.vry - D_80170608.vpy;
        cam->ang.vz = 0;
        cam->ang.vx = func_8006201C(-y, func_8005FE4C(x * x + z * z)) & 0xFFF;
        cam->ang.vy = func_8006201C(x, z) & 0xFFF;
        func_8006161C(&cam->ang, &cam->rot);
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
    view->vpx = (*(Unk80170608 *)&D_80170608).vpx;
    view->vpy = (*(Unk80170608 *)&D_80170608).vpy;
    view->vpz = (*(Unk80170608 *)&D_80170608).vpz;
    view->vrx = (*(Unk80170608 *)&D_80170608).vrx;
    view->vry = (*(Unk80170608 *)&D_80170608).vry;
    view->vrz = (*(Unk80170608 *)&D_80170608).vrz;
    func_8005EDCC(view);
    arg0->mat = D_80185828;
    dx = (*(Unk80170608 *)&D_80170608).vrx - (*(Unk80170608 *)&D_80170608).vpx;
    dz = (*(Unk80170608 *)&D_80170608).vrz - (*(Unk80170608 *)&D_80170608).vpz;
    dy = (*(Unk80170608 *)&D_80170608).vry - (*(Unk80170608 *)&D_80170608).vpy;
    arg0->ang.vz = 0;
    arg0->ang.vx = func_8006201C(-dy, func_8005FE4C(dx * dx + dz * dz)) & 0xFFF;
    arg0->ang.vy = func_8006201C(dx, dz) & 0xFFF;
    func_8006161C(&arg0->ang, &arg0->rot);
}

void func_80041434(Camera *cam) {
    MATRIX m;
    SVECTOR v;
    VECTOR out;
    s16 one;
    s32 t;

    func_8006161C(&cam->rot, &cam->view);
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
    func_8006161C(&v, &m);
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
    if (func_8005FB2C(cam->rot.vx) != 0) {
        cam->m.m[0][0] = cam->m.m[1][1] = cam->m.m[2][2] = one;
        cam->m.m[1][0] = cam->m.m[0][1] = cam->m.m[1][2] = cam->m.m[2][0] = cam->m.m[2][1] = cam->m.m[0][2] = 0;
        func_80061CDC(-cam->rot.vy, &cam->m);
        m.m[0][1] = m.m[0][2] = m.m[1][0] = m.m[1][1] = m.m[1][2] = m.m[2][0] = 0;
        t = func_8005FA5C(-cam->rot.vx);
        t = (t << 12) / func_8005FB2C(-cam->rot.vx);
        m.m[0][0] = m.m[2][2] = one;
        m.m[2][1] = t;
        func_800608DC(&m, &cam->m);
        cam->m = m;
        func_80061CDC(cam->rot.vy, &cam->m);
    } else {
        cam->m.m[0][0] = cam->m.m[0][1] = cam->m.m[0][2] = cam->m.m[1][0] = cam->m.m[1][1] = cam->m.m[1][2] = cam->m.m[2][0] = cam->m.m[2][1] = cam->m.m[2][2] = 0;
    }
}

void func_80041744(void) {
    RECT rect;

    func_80059000(0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 512;
    rect.h = 480;
    ClearImage(&rect, 0, 0, 0);
    func_80059584((u32 *)0x801E8070, 0x41A);
    func_80059584((u32 *)0x801E9148, 0x41A);
    D_801C3A20 = 0;
    D_80185BD8 = 0;
    func_80059000(1);
}

void func_800417C8(void) {
    s32 x = 0;
    s32 y = 0;
    s32 wi = 1;
    s32 hi = 1;
    DISPENV disp;
    WidthTable w_tbl = { { 640, 512, 384, 320, 256 } };
    s32 h_tbl[2] = { 480, 240 };

    func_8006289C(0);
    (*(PadSlot (*)[4])&D_801C2128)[0].u.p[0] = (*(PadSlot (*)[4])&D_801C2128)[1].u.p[0];
    do {
        if ((*(PadSlot (*)[4])&D_801C2128)[0].u.p[0] & 0x1000) {
            y -= 8;
        }
        if ((*(PadSlot (*)[4])&D_801C2128)[0].u.p[0] & 0x4000) {
            y += 8;
        }
        if ((*(PadSlot (*)[4])&D_801C2128)[0].u.p[0] & 0x8000) {
            x -= 8;
        }
        if ((*(PadSlot (*)[4])&D_801C2128)[0].u.p[0] & 0x2000) {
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
        func_800576E0(&disp, x, y, w_tbl.v[wi], h_tbl[hi]);
        func_8006289C(0);
        func_800598C8(&disp);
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
