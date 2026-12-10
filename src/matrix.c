#include "game.h"
#include "psyq.h"
MATRIX *g_matrix_identity;
MatrixStack *g_matrix_stack;
MATRIX *g_matrix_translate;

s16 Math_Asin(s32 x);

void Matrix_CopyIdentity(s32 *dst);

void Matrix_Multiply(MATRIX *m) {
    CompMatrix(g_matrix, m, g_matrix);
}

void Matrix_Load(MATRIX *m)
{
    s32 *src;
    s32 *dst;
    s32 i;

    if (m == NULL) {
        Matrix_CopyIdentity(g_matrix);
    } else {
        src = (s32 *)m;
        dst = (s32 *)g_matrix;
        for (i = 8; i != 0; i--) {
            *dst++ = *src++;
        }
    }
}

void Matrix_CopyIdentity(s32 *dst) {
    s32 *src;
    s32 i;

    src = g_matrix_identity;
    for (i = 8; i != 0; i--) {
        *dst++ = *src++;
    }
}

void Matrix_Store(MATRIX *dst) {
    s32 *d = (s32 *)dst;
    s32 *s = (s32 *)g_matrix;
    s32 i;

    for (i = 8; i != 0; i--) {
        *d++ = *s++;
    }
}

void Matrix_Push(void) {
    s32 *src = (s32 *)g_matrix;
    s32 *dst = (s32 *)&g_matrix_stack->stack[g_matrix_stack->sp];
    s32 i;

    for (i = 8; i != 0; i--) {
        *dst++ = *src++;
    }
    g_matrix_stack->sp++;
}

void Matrix_Pop(void) {
    s32 *src = (s32 *)(&g_matrix_stack->stack[g_matrix_stack->sp] - 1);
    s32 *dst = (s32 *)g_matrix;
    s32 i;

    for (i = 8; i != 0; i--) {
        *dst++ = *src++;
    }
    g_matrix_stack->sp--;
}

void Matrix_Identity(MATRIX *mat) {
    s32 *p = (s32 *)mat;
    s32 i;

    for (i = 7; i >= 0; i--) {
        *p++ = 0;
    }
    mat->m[2][2] = 0x1000;
    mat->m[1][1] = 0x1000;
    mat->m[0][0] = 0x1000;
}

void Matrix_Zero(s32 *dst) {
    s32 i;

    for (i = 8; i != 0; i--) {
        *dst++ = 0;
    }
}

void Matrix_MakeScale(s16 *scale, MATRIX *m)
{
    s32 *src = (s32 *)g_matrix_identity;
    s32 *dst = (s32 *)m;
    s32 i;

    for (i = 8; i != 0; i--) {
        *dst++ = *src++;
    }
    m->m[0][0] = *scale++;
    m->m[1][1] = *scale++;
    m->m[2][2] = *scale;
}

void Matrix_Translate(s32 x, s32 y, s32 z)
{
    MATRIX *m = g_matrix_translate;

    m->t[0] = x;
    m->t[1] = y;
    m->t[2] = z;
    CompMatrix(g_matrix, m, g_matrix);
}

void Matrix_ScalePercent(s32 x, s32 y, s32 z) {
    VECTOR v;

    v.vx = (x << 12) / 100;
    v.vy = (y << 12) / 100;
    v.vz = (z << 12) / 100;
    ScaleMatrix(g_matrix, &v);
}

void Matrix_RotateXYZ(void *angles)
{
    RotMatrix(angles, g_matrix_work);
    SetRotMatrix(g_matrix);
    MulRotMatrix0(g_matrix_work, g_matrix);
}

void Matrix_RotateYXZ(void *angles)
{
    RotMatrixYXZ(angles, g_matrix_work);
    SetRotMatrix(g_matrix);
    MulRotMatrix0(g_matrix_work, g_matrix);
}

void Matrix_RotateZYX(void *angles)
{
    RotMatrixZYX(angles, g_matrix_work);
    SetRotMatrix(g_matrix);
    MulRotMatrix0(g_matrix_work, g_matrix);
}

void Matrix_Rotate(s32 angle, u8 axis) {
    s32 *src = (s32 *)g_matrix_identity;
    s32 *dst = (s32 *)g_matrix_work;
    s32 i;

    for (i = 8; i != 0; i--) {
        *dst++ = *src++;
    }
    switch (axis) {
    case 'x':
        RotMatrixX(angle, g_matrix_work);
        SetRotMatrix(g_matrix);
        MulRotMatrix0(g_matrix_work, g_matrix);
        break;
    case 'y':
        RotMatrixY(angle, g_matrix_work);
        SetRotMatrix(g_matrix);
        MulRotMatrix0(g_matrix_work, g_matrix);
        break;
    case 'z':
        RotMatrixZ(angle, g_matrix_work);
        SetRotMatrix(g_matrix);
        MulRotMatrix0(g_matrix_work, g_matrix);
        break;
    }
}

void Matrix_ToEuler(SVECTOR *rot, MATRIX *m) {
    rot->vy = Math_Asin(m->m[0][2]);
    if (m->m[0][0] == 0 && m->m[0][1] == 0) {
        if (m->m[1][1] > 0) {
            rot->vx = 0;
        } else {
            rot->vx = 0x800;
        }
        rot->vz = 0;
    } else {
        rot->vx = ratan2(-m->m[1][2], m->m[2][2]);
        rot->vz = ratan2(-m->m[0][1], m->m[0][0]);
    }
}
