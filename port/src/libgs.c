/* libgs functions the game uses that PsyZ does not have, translated from the
 * PSY-Q 4.1 code in MAIN.BIN (build/split/asm/sdk.s). Arithmetic is 32-bit and
 * wraps like the R3000's (the port builds with -fwrapv). */
#include <stdio.h>
#include "common.h"
#include "psyq.h"
#include "../psyz/decomp/src/libgs/libgs_private.h"

#undef GsInitGraph

/* libgs globals the game reads directly: the identity matrix (GsIDMATRIX),
 * the identity matrix with the screen's aspect ratio in m[1][1]
 * (GsIDMATRIX2), and the world-to-screen matrix (GsWSMATRIX). */
extern MATRIX GsIDMATRIX;
extern MATRIX GsIDMATRIX2;
extern MATRIX GsWSMATRIX;

static s32 screen_w;
static s32 screen_h;

/* GsInitGraph also sets up libgs's matrices, which PsyZ's version leaves
 * out (func_8005DE44 in the original). */
void PortGsInitGraph(unsigned short x, unsigned short y, unsigned short intmode,
                     unsigned short dith, unsigned short vrammode) {
    MATRIX id = {{{0x1000, 0, 0}, {0, 0x1000, 0}, {0, 0, 0x1000}}, {0, 0, 0}};

    GsInitGraph(x, y, intmode, dith, vrammode);
    screen_w = x;
    screen_h = y;
    GsIDMATRIX = id;
    GsIDMATRIX2 = id;
    GsIDMATRIX2.m[1][1] = ((screen_h << 14) / screen_w) / 3;
}

/* The original also resets three libgs lighting and clip values that only
 * libgs's own object sorters read; the game uses none of those. */
void GsInit3D(void) {
    POSITION.offx = screen_w / 2;
    POSITION.offy = screen_h / 2;
    GsSetDrawBuffOffset();
}

/* GTE LZCR: the number of leading bits equal to the sign bit. */
static s32 Lzc(s32 a) {
    u32 v = a < 0 ? ~(u32)a : (u32)a;
    s32 n = 0;
    if (v == 0) {
        return 32;
    }
    while (!(v & 0x80000000)) {
        v <<= 1;
        n++;
    }
    return n;
}

/* Six steps of hyperbolic CORDIC, step 4 repeated. */
static s32 csqrt_1(s32 a) {
    s32 x[8];
    s32 y[8];
    s32 i;

    x[1] = a + 0x5D50AD;
    y[1] = a - 0x5D50AD;
    for (i = 1; i < 7; i++) {
        if (i == 4) {
            s32 xs = x[4];
            s32 ys = y[4];
            if (ys >= 0) {
                x[4] = xs - (ys >> 4);
                y[4] = ys - (xs >> 4);
            } else {
                x[4] = xs + (ys >> 4);
                y[4] = ys + (xs >> 4);
            }
            if (y[4] >= 0) {
                x[5] = x[4] - (y[4] >> 4);
                y[5] = y[4] - (x[4] >> 4);
            } else {
                x[5] = x[4] + (y[4] >> 4);
                y[5] = y[4] + (x[4] >> 4);
            }
        } else if (y[i] >= 0) {
            x[i + 1] = x[i] - (y[i] >> i);
            y[i + 1] = y[i] - (x[i] >> i);
        } else {
            x[i + 1] = x[i] + (y[i] >> i);
            y[i + 1] = y[i] + (x[i] >> i);
        }
    }
    return x[7];
}

static s32 csqrt(s32 a) {
    s32 n;
    s32 s;

    if (a == 0) {
        return 0;
    }
    n = 8 - Lzc(a);
    if (n >= 0) {
        s = n >> 1;
        a >>= s * 2;
    } else {
        s = (n >> 1) + 1;
        a <<= -(s * 2);
    }
    s -= 6;
    if (s < 0) {
        return csqrt_1(a) >> -s;
    }
    return csqrt_1(a) << s;
}

static s32 DivS(s32 a, s32 b) { return b == 0 ? 0 : a / b; }
static u32 DivU(u32 a, u32 b) { return b == 0 ? 0 : a / b; }

/* Rotation of angle (sine s, cosine c) about axis 'x', 'y' or 'z'. */
static void Gssub_make_matrix(MATRIX *m, s16 s, s16 c, char axis) {
    *m = GsIDMATRIX;
    switch (axis) {
    case 'X':
    case 'x':
        m->m[1][1] = c;
        m->m[2][2] = c;
        m->m[1][2] = -s;
        m->m[2][1] = s;
        break;
    case 'Y':
    case 'y':
        m->m[0][0] = c;
        m->m[2][2] = c;
        m->m[0][2] = s;
        m->m[2][0] = -s;
        break;
    case 'Z':
    case 'z':
        m->m[0][0] = c;
        m->m[1][1] = c;
        m->m[0][1] = -s;
        m->m[1][0] = s;
        break;
    }
}

/* One component of sqrt(part / whole) in 4.12, with the sign of sign_of.
 * The SDK takes the plain quotient of two square roots when part is
 * large, and csqrt of a scaled quotient otherwise. */
static s32 Ratio(s32 diff, s32 part, s32 whole, s32 negate) {
    s32 sh = 12 - Lzc(part);
    s32 r;

    if (sh < 0) {
        r = DivS(diff << 12, SquareRoot0(whole));
    } else {
        r = csqrt(DivU((u32)part << (12 - sh), (u32)whole >> sh));
        if (diff < 0) {
            r = -r;
        }
    }
    return negate ? -r : r;
}

void GsSetRefView2L(GsRVIEW2 *pv) {
    static int warned;
    MATRIX rot;
    VECTOR v;
    s32 dx = pv->vrx - pv->vpx;
    s32 dy = pv->vry - pv->vpy;
    s32 dz = pv->vrz - pv->vpz;
    s32 r2;
    s32 h2;
    s32 s;
    s32 c;
    s32 sh;

    GsWSMATRIX = GsIDMATRIX2;
    gte_rotate_z_matrix(&GsWSMATRIX, -pv->rz);
    r2 = dx * dx + dy * dy + dz * dz;
    if (r2 == 0) {
        return;
    }

    s = Ratio(dy, dy * dy, r2, 0);
    h2 = dx * dx + dz * dz;
    sh = 12 - Lzc(h2);
    if (sh < 0) {
        c = DivS(SquareRoot0(h2) << 12, SquareRoot0(r2));
    } else {
        c = csqrt(DivU((u32)h2 << (12 - sh), (u32)r2 >> sh));
    }
    Gssub_make_matrix(&rot, s, c, 'x');
    MulMatrix(&GsWSMATRIX, &rot);

    if (h2 != 0) {
        s = Ratio(dx, dx * dx, h2, 1);
        c = Ratio(dz, dz * dz, h2, 0);
        Gssub_make_matrix(&rot, s, c, 'y');
        MulMatrix(&GsWSMATRIX, &rot);
    }

    v.vx = -pv->vpx;
    v.vy = -pv->vpy;
    v.vz = -pv->vpz;
    ApplyMatrixLV(&GsWSMATRIX, &v, (VECTOR *)GsWSMATRIX.t);
    if (pv->super != NULL && !warned) {
        warned = 1;
        fprintf(stderr, "[libgs] GsSetRefView2L: parent coordinates ignored\n");
    }
}

void gte_apply_matrixl(MATRIX *m, s32 x, s32 y, s32 z, s32 *ox, s32 *oy,
                       s32 *oz) {
    if (m->m[0][0] == 0x1000 && m->m[0][1] == 0 && m->m[0][2] == 0) {
        *ox = x;
    } else {
        *ox = (m->m[0][0] * x + m->m[0][1] * y + m->m[0][2] * z) >> 12;
    }
    if (m->m[1][0] == 0 && m->m[1][1] == 0x1000 && m->m[1][2] == 0) {
        *oy = y;
    } else {
        *oy = (m->m[1][0] * x + m->m[1][1] * y + m->m[1][2] * z) >> 12;
    }
    if (m->m[2][0] == 0 && m->m[2][1] == 0 && m->m[2][2] == 0x1000) {
        *oz = z;
    } else {
        *oz = (m->m[2][0] * x + m->m[2][1] * y + m->m[2][2] * z) >> 12;
    }
}

/* m = m * Rz(angle / 360), angle / 360 in 4096-per-turn units. */
void gte_rotate_z_matrix(MATRIX *m, s32 angle) {
    s32 a = angle / 360;
    s32 c = rcos(a);
    s32 s = rsin(a);
    MATRIX r = {{{0}}, {0, 0, 0}};

    if (angle == 0) {
        return;
    }
    r.m[0][0] = c;
    r.m[0][1] = -s;
    r.m[1][0] = s;
    r.m[1][1] = c;
    r.m[2][2] = 0x1000;
    MulMatrix(m, &r);
}
