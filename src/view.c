#include "game.h"
MATRIX *g_light_matrix;
MATRIX *g_light_color_matrix;
SVECTOR *g_view_angles;
s16 g_light_colors[4][3];

VECTOR *g_scratch_vec_unused0;
VECTOR *g_view_scale;
extern s32 *g_scratch_sxy0;
extern s32 *g_scratch_sxy1;
extern s32 *g_scratch_sxy2;
VECTOR *g_scratch_vec_unused1;
VECTOR *g_scratch_vec_unused2;
MATRIX *g_view_scale_matrix;
MATRIX *g_scratch_matrix_unused;
u8 *g_view_color;
void SetColorMatrix(MATRIX *m);
void Light_Enable(s32 i, s32 enable);

static inline void Matrix_Clear(MATRIX *m) {
    s32 i = 8;
    s32 *p = (s32 *)m;
    do {
        *p++ = 0;
    } while (--i != 0);
}

s32 g_light_enabled[] = { 0, 0 };

void Matrix_InitScratch(void) {
    g_view_matrix = (MATRIX *)HW_PTR(0x1F800100);
    g_matrix = (MATRIX *)HW_PTR(0x1F800120);
    g_matrix_work = (MATRIX *)HW_PTR(0x1F800140);
    g_matrix_identity = (MATRIX *)HW_PTR(0x1F800160);
    g_scratch_matrix_unused = (MATRIX *)HW_PTR(0x1F800180);
    g_light_matrix = (MATRIX *)HW_PTR(0x1F8001A0);
    g_light_color_matrix = (MATRIX *)HW_PTR(0x1F8001C0);
    g_scratch_vec_unused0 = (VECTOR *)HW_PTR(0x1F8001E0);
    g_view_scale = (VECTOR *)HW_PTR(0x1F8001F0);
    g_scratch_svec = (SVECTOR *)HW_PTR(0x1F800200);
    g_scratch_vec_unused1 = (VECTOR *)HW_PTR(0x1F800210);
    g_scratch_vec_unused2 = (VECTOR *)HW_PTR(0x1F800220);
    g_view_angles = (SVECTOR *)HW_PTR(0x1F800230);
    g_view_color = (s32 *)HW_PTR(0x1F800238);
    g_scratch_sxy0 = (s32 *)HW_PTR(0x1F80023C);
    g_scratch_sxy1 = (s32 *)HW_PTR(0x1F800240);
    g_scratch_sxy2 = (s32 *)HW_PTR(0x1F800244);
    g_matrix_translate = (MATRIX *)HW_PTR(0x1F800260);
    g_view_scale_matrix = (MATRIX *)HW_PTR(0x1F800280);
    g_matrix_stack = (MatrixStack *)HW_PTR(0x1F8002A0);
    g_matrix_stack->sp = 0;
    g_view_scale->vy = 0x1000;
    g_view_scale->vz = 0x1000;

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
    Matrix_Clear(g_light_matrix);
    Matrix_Clear(g_light_color_matrix);

    SetGeomOffset(0xA0, 0x78);
}

void View_SetProjection(s32 fov, s32 dist) {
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
    g_view_scale->vx = (dist << 12) / 10;
    src = (s32 *)g_matrix_identity;
    dst = (s32 *)g_view_scale_matrix;
    for (i = 8; i != 0; i--) {
        *dst++ = *src++;
    }
    ScaleMatrix(g_view_scale_matrix, g_view_scale);
}

void View_LookAt(s32 x0, s32 y0, s32 z0, s32 x1, s32 y1, s32 z1, s32 roll) {
    s32 dx;
    s32 dz;
    s32 *src;
    s32 *dst;
    s32 i;

    dz = z1 - z0;
    g_view_angles->vy = ratan2(x0 - x1, dz);
    dx = x1 - x0;
    g_view_angles->vx = ratan2(y1 - y0, SquareRoot0(dx * dx + dz * dz));
    g_view_angles->vz = -((roll + 1800) << 12) / 3600;
    src = (s32 *)g_matrix_identity;
    dst = (s32 *)g_view_matrix;
    for (i = 8; i != 0; i--) {
        *dst++ = *src++;
    }
    RotMatrixY(g_view_angles->vy, g_view_matrix);
    RotMatrixX(g_view_angles->vx, g_view_matrix);
    RotMatrixZ(g_view_angles->vz, g_view_matrix);
    *g_matrix_translate->t = -x0;
    g_matrix_translate->t[1] = -y0;
    g_matrix_translate->t[2] = -z0;
    CompMatrix(g_view_matrix, g_matrix_translate, g_view_matrix);
    CompMatrix(g_view_scale_matrix, g_view_matrix, g_view_matrix);
}

void View_SetColor(u8 arg0, u8 arg1, u8 arg2) {
    g_view_color[0] = arg0;
    g_view_color[1] = arg1;
    g_view_color[2] = arg2;
}

void Light_SetAmbient(s32 r, s32 g, s32 b) {
    SetBackColor(r, g, b);
}

void Light_Set(s32 i, s32 x, s32 y, s32 z, s32 r, s32 g, s32 b) {
    VECTOR v;

    v.vx = -x;
    v.vy = -y;
    v.vz = -z;
    VectorNormalS(&v, g_light_matrix->m[i]);
    g_light_colors[i][0] = r * 16;
    g_light_colors[i][1] = g * 16;
    g_light_colors[i][2] = b * 16;
    Light_Enable(i, g_light_enabled[i]);
}

void Light_Enable(s32 i, s32 enable) {
    g_light_enabled[i] = enable;
    if (enable == 0) {
        g_light_color_matrix->m[2][i] = 0;
        g_light_color_matrix->m[1][i] = 0;
        g_light_color_matrix->m[0][i] = 0;
    } else {
        g_light_color_matrix->m[0][i] = g_light_colors[i][0];
        g_light_color_matrix->m[1][i] = g_light_colors[i][1];
        g_light_color_matrix->m[2][i] = g_light_colors[i][2];
    }
    SetColorMatrix(g_light_color_matrix);
}
