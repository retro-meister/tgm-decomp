/* libgte functions the game uses that PsyZ does not have, translated from the
 * SDK code in MAIN.BIN. */
#include <psyz.h>
#include <libgte.h>

static short Clamp16(int v) {
    return v < -0x8000 ? -0x8000 : v > 0x7FFF ? 0x7FFF : v;
}

/* m1 = R * m0, where R is the GTE's rotation matrix. The SDK runs one MVMVA
 * per column of m0 (sf = 1, no translation, IR saturated to 16 bits) and
 * leaves m1's translation as it was. */
MATRIX* MulRotMatrix0(MATRIX* m0, MATRIX* m1) {
    MATRIX r;
    short out[3][3];
    int i, j;
    ReadRotMatrix(&r);
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 3; i++) {
            long long sum = (long long)r.m[i][0] * m0->m[0][j] +
                            (long long)r.m[i][1] * m0->m[1][j] +
                            (long long)r.m[i][2] * m0->m[2][j];
            sum >>= 12;
            out[i][j] = Clamp16(sum < -0x10000 ? -0x10000 : sum > 0x10000 ? 0x10000 : (int)sum);
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            m1->m[i][j] = out[i][j];
        }
    }
    return m1;
}

/* Scales row i of m by v[i] (ScaleMatrix scales columns). */
MATRIX* ScaleMatrixL(MATRIX* m, VECTOR* v) {
    long s[3];
    int i, j;
    s[0] = v->vx;
    s[1] = v->vy;
    s[2] = v->vz;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            m->m[i][j] = (short)((int)(m->m[i][j] * s[i]) >> 12);
        }
    }
    return m;
}
