#include "game.h"
MATRIX *g_matrix_work;

typedef struct {
    s32 offset;
    s16 x;
    s16 y;
    s16 cx;
    s16 cy;
} BgTim;

s32 g_bg3d_unused;
s16 g_bg3d_bob_angles[130];
void Matrix_Load(MATRIX *m);
void Matrix_Translate(s32 x, s32 y, s32 z);
void Matrix_ScalePercent(s32 x, s32 y, s32 z);
MATRIX GsIDMATRIX;
#define SCRATCH_MTX ((MATRIX *)HW_PTR(0x1F800200))
extern u16 g_pad_repeat[2];
void Bg3D_Load(void);
void Bg3D_Draw(void);
void Bg3D_DrawBobbing(void *obj, s32 idx, u16 *angles);

u8 g_bg3d_clear_colors[][3] = {
    { 0xC8, 0x78, 0x50 },
    { 0, 0, 0 },
    { 0, 0xA0, 0x46 },
    { 0, 0, 0x80 },
    { 0, 0, 0 },
    { 0, 0x40, 0 },
    { 0, 0x80, 0xFF },
    { 0, 0, 0 },
};

char g_bg3d_tims_0[][0x10] = {
    { 0, 0, 0, 0, 0, 2, 0, 1, 0, 0, -27, 1, -128, 50, 0, 0 },
    { -64, 3, 0, 1, 0, 0, -26, 1, 0, 7, 0, 0, -32, 3, 0, 1 },
    { 16, 0, -26, 1, -1, -1, -1, -1, 0, 0, 0, 0, 0, 0, 0, 0 },
};

s32 g_bg3d_tims_1[] = {
    0, 24576960, 31850496, 6184, 29033408, 31850512, 12368, 16778176, 31850496, 15764, 16778190,
    31850496, 19160, 16778218, 31850512, 22556, 16778204, 31850512, -1, 0, 0,
};

s32 g_bg3d_tims_2[] = {
    0, 16778176, 31850496, 3264, 24642496, 31850560, 5888, 16778212, 31850512, 6912, 16778224,
    31850512, 7696, 22021072, 31850512, 8560, 22021056, 31850512, 9016, 22021063, 31850512, -1, 0,
    0,
};

s32 g_bg3d_tims_3[] = { 0, 16778176, 31850496, 8256, 25166784, 31850528, 9472, 16778208, 31850512, -1, 0, 0 };

s32 g_bg3d_tims_4[] = {
    0, 16778176, 31850496, 2952, 16778195, 31850512, 4336, 16778210, 31850528, 6272, 21758912,
    31850544, 11036, 16778228, 31850560, -1, 0, 0,
};

s32 g_bg3d_tims_5[] = {
    0, 16778176, 31850496, 3264, 22021056, 31850528, 5376, 22021056, 31850544, 7488, 22021056,
    31850560, 9600, 16778196, 31850512, 12864, 22021072, 31850528, 14976, 22021072, 31850544, 17088,
    22021072, 31850560, -1, 0, 0,
};

s32 g_bg3d_tims_6[] = {
    0, 16777728, 31784960, 1792, 21496320, 31784960, 3584, 26214912, 31784960, 5376, 16778176,
    31850496, 15296, 16778204, 31850512, -1, 0, 0,
};

BgTim *g_bg3d_tims[] = {
    g_bg3d_tims_0, g_bg3d_tims_1, g_bg3d_tims_2, g_bg3d_tims_3,
    g_bg3d_tims_4, g_bg3d_tims_5, g_bg3d_tims_6,
};

void *g_bg3d_floater_models[] = {
    (void *)RAM_PTR(0x801D8C70), (void *)RAM_PTR(0x801D9690),
    (void *)RAM_PTR(0x801DA024), (void *)RAM_PTR(0x801DAA44),
};

void Bg3D_ThreadMain(void) {
    for (;;) {
        while (g_mode_flags_latched & 0x40) {
            Task_Yield();
        }
        Bg3D_Load();
        for (;;) {
            do {
                Task_Yield();
            } while (g_mode_flags_latched & 1);
            if (g_mode_flags_latched & 0x40) {
                break;
            }
            Bg3D_Draw();
        }
    }
}

void Bg3D_Load(void) {
    BgTim *tim;
    s32 *p;
    s32 i;

    File_Load((void *)RAM_PTR(0x801C9000), g_bg3d_tims_0[g_scene.bg]);
    for (tim = g_bg3d_tims[g_scene.bg]; (i = tim->offset) >= 0; tim++) {
        Tim_Upload(i + RAM_PTR(0x801C9000), tim->x, tim->y, (tim->cy << 6) | (((u16)tim->cx >> 4) & 0x3F));
    }
    setRGB0(&DB_BUF[0].draw, g_bg3d_clear_colors[g_scene.bg][0], g_bg3d_clear_colors[g_scene.bg][1],
            g_bg3d_clear_colors[g_scene.bg][2]);
    setRGB0(&DB_BUF[1].draw, g_bg3d_clear_colors[g_scene.bg][0], g_bg3d_clear_colors[g_scene.bg][1],
            g_bg3d_clear_colors[g_scene.bg][2]);

    p = &g_bg3d_unused;
    i = 0x41;
    do {
        *p++ = 0;
    } while (--i != 0);

    switch (g_scene.bg) {
    case 1:
        g_bg3d_bob_angles[0] = -0x800;
        g_bg3d_bob_angles[2] = -0x200;
        g_bg3d_bob_angles[1] = 0;
        g_bg3d_bob_angles[3] = 0x300;
        break;
    case 5:
        g_bg3d_bob_angles[0] = -0x800;
        g_bg3d_bob_angles[1] = 0;
        break;
    }
}

void Bg3D_Draw(void) {
    Matrix_Load(NULL);
    Matrix_Translate(0, -40, -400);
    Matrix_ScalePercent(200, 200, 200);
    Matrix_Rotate(0x800, 'x');
    CompMatrix(g_view_matrix, g_matrix, g_matrix_work);
    SetRotMatrix(g_matrix_work);
    SetTransMatrix(g_matrix_work);
    switch (g_scene.bg) {
    case 0:
        Model_Draw(RAM_PTR(0x801CEEC4), &g_db->ot[0x40], g_db_index);
        break;
    case 1:
        Model_Draw(RAM_PTR(0x801CF564), &g_db->ot[0x40], g_db_index);
        Bg3D_DrawFloaters();
        break;
    case 2:
        Model_Draw(RAM_PTR(0x801CB604), &g_db->ot[0x40], g_db_index);
        break;
    case 3:
        Model_Draw(RAM_PTR(0x801CC744), &g_db->ot[0x40], g_db_index);
        break;
    case 4:
        Model_Draw(RAM_PTR(0x801CBD60), &g_db->ot[0x40], g_db_index);
        break;
    case 5:
        Model_Draw(RAM_PTR(0x801CDB04), &g_db->ot[0x40], g_db_index);
        Bg3D_DrawBobbing(RAM_PTR(0x801D8C40), 0, g_bg3d_bob_angles);
        Bg3D_DrawBobbing(RAM_PTR(0x801DBBD8), 1, g_bg3d_bob_angles);
        break;
    case 6:
        Model_Draw(RAM_PTR(0x801CF284), &g_db->ot[0x40], g_db_index);
        break;
    }
}

void Bg3D_DrawFloaters(void) {
    MATRIX *m = (MATRIX *)HW_PTR(0x1F800200);
    s32 i;

    for (i = 0; i < 4; i++) {
        g_bg3d_bob_angles[i] += 0x80;
        *m = GsIDMATRIX;
        m->t[1] = rcos((s16)g_bg3d_bob_angles[i]) * 7 >> 12;
        CompMatrix(g_matrix_work, m, m);
        SetTransMatrix(m);
        Model_Draw(g_bg3d_floater_models[i], &g_db->ot[0x40], g_db_index);
    }
}

void Bg3D_DrawBobbing(void *obj, s32 idx, u16 *angles) {
    *SCRATCH_MTX = GsIDMATRIX;
    if (!(g_mode_flags_latched & 3)) {
        angles[idx] = (angles[idx] + 0x80) & 0xFFF;
    }
    SCRATCH_MTX->t[1] = rcos((s16)angles[idx]) * 8 >> 12;
    CompMatrix(g_matrix_work, SCRATCH_MTX, SCRATCH_MTX);
    SetTransMatrix(SCRATCH_MTX);
    Model_Draw(obj, &g_db->ot[0x40], g_db_index);
}

void Bg3D_Stub(void) {
}

s32 Pad_StepValue(s32 pad, s32 val, s32 min, s32 max) {
    u16 btn = g_pad_repeat[pad & 1];

    if (pad & 2) {
        if (btn & 0x4000) {
            val--;
        }
        if (btn & 0x1000) {
            val++;
        }
    } else {
        if (btn & 0x8000) {
            val--;
        }
        if (btn & 0x2000) {
            val++;
        }
    }
    if (val < min) {
        val = min;
    }
    if (val > max) {
        val = max;
    }
    return val;
}
