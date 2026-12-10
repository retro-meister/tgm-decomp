#include "game.h"
MATRIX *D_801C1214;
MATRIX *D_801C11FC;
SVECTOR *D_801857B0;
s16 D_8012B568[4][3];

VECTOR *D_80170284;
VECTOR *D_80170290;
extern s32 *D_80176924;
extern s32 *D_80176928;
extern s32 *D_8017692C;
VECTOR *D_80185BCC;
VECTOR *D_80185BD4;
MATRIX *D_801C2124;
MATRIX *D_801C214C;
u8 *D_80170C80;
void SetColorMatrix(MATRIX *m);
void func_80031B98(s32 i, s32 enable);

static inline void Matrix_Clear(MATRIX *m) {
    s32 i = 8;
    s32 *p = (s32 *)m;
    do {
        *p++ = 0;
    } while (--i != 0);
}

s32 D_80072C78[] = { 0, 0 };

void Matrix_InitScratch(void) {
    D_801C2150 = (MATRIX *)HW_PTR(0x1F800100);
    g_matrix = (MATRIX *)HW_PTR(0x1F800120);
    g_matrix_work = (MATRIX *)HW_PTR(0x1F800140);
    g_matrix_identity = (MATRIX *)HW_PTR(0x1F800160);
    D_801C214C = (MATRIX *)HW_PTR(0x1F800180);
    D_801C1214 = (MATRIX *)HW_PTR(0x1F8001A0);
    D_801C11FC = (MATRIX *)HW_PTR(0x1F8001C0);
    D_80170284 = (VECTOR *)HW_PTR(0x1F8001E0);
    D_80170290 = (VECTOR *)HW_PTR(0x1F8001F0);
    D_80185BC8 = (SVECTOR *)HW_PTR(0x1F800200);
    D_80185BCC = (VECTOR *)HW_PTR(0x1F800210);
    D_80185BD4 = (VECTOR *)HW_PTR(0x1F800220);
    D_801857B0 = (SVECTOR *)HW_PTR(0x1F800230);
    D_80170C80 = (s32 *)HW_PTR(0x1F800238);
    D_80176924 = (s32 *)HW_PTR(0x1F80023C);
    D_80176928 = (s32 *)HW_PTR(0x1F800240);
    D_8017692C = (s32 *)HW_PTR(0x1F800244);
    g_matrix_translate = (MATRIX *)HW_PTR(0x1F800260);
    D_801C2124 = (MATRIX *)HW_PTR(0x1F800280);
    g_matrix_stack = (MatrixStack *)HW_PTR(0x1F8002A0);
    g_matrix_stack->sp = 0;
    D_80170290->vy = 0x1000;
    D_80170290->vz = 0x1000;

    {
        s32 i;
        s32 *p = (s32 *)g_matrix_identity;
        MATRIX *m = g_matrix_identity;
        for (i = 0; i < 8; i++) {
            *p++ = 0;
        }
        m->m[0][0] = m->m[1][1] = m->m[2][2] = 0x1000;
    }
    {
        s32 i;
        MATRIX *m = g_matrix_translate;
        s32 *p = (s32 *)m;
        for (i = 0; i < 8; i++) {
            *p++ = 0;
        }
        *m->m[0] = 0x1000;
        m->m[2][2] = 0x1000;
        m->m[1][1] = 0x1000;
    }
    Matrix_Clear(D_801C1214);
    Matrix_Clear(D_801C11FC);

    SetGeomOffset(0xA0, 0x78);
}

void func_800317AC(s32 fov, s32 dist) {
    s32 a;
    s32 *src;
    s32 *dst;
    s32 i;

    if (fov < 0x14) {
        fov = 0x14;
    } else if (fov >= 0x6FF) {
        fov = 0x6FE;
    }
    a = (fov << 11) / 3600;
    SetGeomScreen(rcos(a) * 240 / (rsin(a) * 2));
    D_80170290->vx = (dist << 12) / 10;
    src = (s32 *)g_matrix_identity;
    dst = (s32 *)D_801C2124;
    for (i = 8; i != 0; i--) {
        *dst++ = *src++;
    }
    ScaleMatrix(D_801C2124, D_80170290);
}

void func_800318E4(s32 x0, s32 y0, s32 z0, s32 x1, s32 y1, s32 z1, s32 roll) {
    s32 dx;
    s32 dz;
    s32 *src;
    s32 *dst;
    s32 i;

    dz = z1 - z0;
    D_801857B0->vy = ratan2(x0 - x1, dz);
    dx = x1 - x0;
    D_801857B0->vx = ratan2(y1 - y0, SquareRoot0(dx * dx + dz * dz));
    D_801857B0->vz = -((roll + 1800) << 12) / 3600;
    src = (s32 *)g_matrix_identity;
    dst = (s32 *)D_801C2150;
    for (i = 8; i != 0; i--) {
        *dst++ = *src++;
    }
    RotMatrixY(D_801857B0->vy, D_801C2150);
    RotMatrixX(D_801857B0->vx, D_801C2150);
    RotMatrixZ(D_801857B0->vz, D_801C2150);
    *g_matrix_translate->t = -x0;
    g_matrix_translate->t[1] = -y0;
    g_matrix_translate->t[2] = -z0;
    CompMatrix(D_801C2150, g_matrix_translate, D_801C2150);
    CompMatrix(D_801C2124, D_801C2150, D_801C2150);
}

void func_80031A88(u8 arg0, u8 arg1, u8 arg2) {
    D_80170C80[0] = arg0;
    D_80170C80[1] = arg1;
    D_80170C80[2] = arg2;
}

void func_80031AB0(s32 r, s32 g, s32 b) {
    SetBackColor(r, g, b);
}

void func_80031AD0(s32 i, s32 x, s32 y, s32 z, s32 r, s32 g, s32 b) {
    VECTOR v;

    v.vx = -x;
    v.vy = -y;
    v.vz = -z;
    VectorNormalS(&v, D_801C1214->m[i]);
    D_8012B568[i][0] = r * 16;
    D_8012B568[i][1] = g * 16;
    D_8012B568[i][2] = b * 16;
    func_80031B98(i, D_80072C78[i]);
}

void func_80031B98(s32 i, s32 enable) {
    D_80072C78[i] = enable;
    if (enable == 0) {
        D_801C11FC->m[2][i] = 0;
        D_801C11FC->m[1][i] = 0;
        D_801C11FC->m[0][i] = 0;
    } else {
        D_801C11FC->m[0][i] = D_8012B568[i][0];
        D_801C11FC->m[1][i] = D_8012B568[i][1];
        D_801C11FC->m[2][i] = D_8012B568[i][2];
    }
    SetColorMatrix(D_801C11FC);
}
