#ifndef PSYQ_H
#define PSYQ_H

#include "common.h"
#include "gtemac.h"

#ifdef __psyz
#include "port_sdk.h"
#else

/* Standard Sony PsyQ 4.2 GTE / GPU types */

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    s32 vx, vy, vz;
    s32 pad;
} VECTOR;

typedef struct {
    s16 vx, vy, vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 r, g, b, cd;
} CVECTOR;

typedef struct {
    s16 x, y;
    s16 w, h;
} RECT;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} SPRT;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
} SPRT_16;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
} SPRT_8;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} TILE;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
} POLY_F4;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} POLY_FT4;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} POLY_G4;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} POLY_GT4;

typedef struct {
    u32 tag;
    u32 code[2];
} DR_MODE;

typedef struct {
    u32 tag;
    u32 code[1];
} DR_TPAGE;

typedef struct {
    u32 mode;
    RECT *crect;
    u32 *caddr;
    RECT *prect;
    u32 *paddr;
} TIM_IMAGE;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
} POLY_G3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
} LINE_F2;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
} LINE_G2;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    u32 pad;
} LINE_F3;

typedef struct {
    unsigned addr : 24;
    unsigned len : 8;
} P_TAG;

typedef u32 OT_TYPE;

#define setaddr(p, _addr) (((P_TAG *)(p))->addr = (u32)(_addr))
#define getaddr(p) (u32)(((P_TAG *)(p))->addr)
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)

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
    u8 dr_env[0x40];
} DRAWENV;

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
    s16 left;
    s16 right;
} SpuVolume;

typedef struct {
    SpuVolume volume;
    s32 reverb;
    s32 mix;
} SpuExtAttr;

typedef struct {
    u32 mask;
    SpuVolume mvol;
    SpuVolume mvolmode;
    SpuVolume mvolx;
    SpuExtAttr cd;
    SpuExtAttr ext;
} SpuCommonAttr;

#define SPU_COMMON_MVOLL (1 << 0)
#define SPU_COMMON_MVOLR (1 << 1)
#define SPU_COMMON_MVOLMODEL (1 << 2)
#define SPU_COMMON_MVOLMODER (1 << 3)

/* Known PsyQ 4.2 SDK prototypes */
void SpuSetCommonAttr(SpuCommonAttr *attr);
void SpuSetKey(s32 on_off, u32 voice_bit);
void InitHeap(u32 *head, u32 size);
s32 strcmp(const char *s1, const char *s2);
char *strcpy(char *dst, const char *src);
s32 strlen(const char *s);
s32 sprintf(char *buf, const char *fmt, ...);
void SetLineF2(void *p);
s32 ClearImage(RECT *rect, u8 r, u8 g, u8 b);
s32 ClearImage2(RECT *rect, u8 r, u8 g, u8 b);
s32 LoadImage(RECT *rect, u32 *p);
s32 StoreImage(RECT *rect, u32 *p);
s32 MoveImage(RECT *rect, s32 x, s32 y);

/* PsyQ libgpu.h primitive macros */
#define setRGB0(p, _r0, _g0, _b0) (p)->r0 = _r0, (p)->g0 = _g0, (p)->b0 = _b0
#define setRGB1(p, _r1, _g1, _b1) (p)->r1 = _r1, (p)->g1 = _g1, (p)->b1 = _b1
#define setRGB2(p, _r2, _g2, _b2) (p)->r2 = _r2, (p)->g2 = _g2, (p)->b2 = _b2
#define setRGB3(p, _r3, _g3, _b3) (p)->r3 = _r3, (p)->g3 = _g3, (p)->b3 = _b3
#define setXY0(p, _x0, _y0) (p)->x0 = (_x0), (p)->y0 = (_y0)
#define setXY2(p, _x0, _y0, _x1, _y1) \
    (p)->x0 = (_x0), (p)->y0 = (_y0), (p)->x1 = (_x1), (p)->y1 = (_y1)
#define setXY4(p, _x0, _y0, _x1, _y1, _x2, _y2, _x3, _y3) \
    (p)->x0 = (_x0), (p)->y0 = (_y0), (p)->x1 = (_x1), (p)->y1 = (_y1), \
    (p)->x2 = (_x2), (p)->y2 = (_y2), (p)->x3 = (_x3), (p)->y3 = (_y3)
#define setXYWH(p, _x0, _y0, _w, _h) \
    (p)->x0 = (_x0), (p)->y0 = (_y0), (p)->x1 = (_x0) + (_w), (p)->y1 = (_y0), \
    (p)->x2 = (_x0), (p)->y2 = (_y0) + (_h), (p)->x3 = (_x0) + (_w), (p)->y3 = (_y0) + (_h)
#define setUV0(p, _u0, _v0) (p)->u0 = (_u0), (p)->v0 = (_v0)
#define setUV4(p, _u0, _v0, _u1, _v1, _u2, _v2, _u3, _v3) \
    (p)->u0 = (_u0), (p)->v0 = (_v0), (p)->u1 = (_u1), (p)->v1 = (_v1), \
    (p)->u2 = (_u2), (p)->v2 = (_v2), (p)->u3 = (_u3), (p)->v3 = (_v3)

void ChangeTh(u32 thread);
void ClearOTagR(OT_TYPE *ot, s32 n);
void CompMatrix(MATRIX *a, MATRIX *b, MATRIX *c);
void DrawOTag(OT_TYPE *ot);
s32 DrawSync(s32 mode);
void EnableEvent(s32);
s16 GetRCnt(u32);
void GsInit3D(void);
void GsInitGraph(u16, u16, s32, s32, s32);
void GsSetRefView2L(GsRVIEW2 *pv);
void KanjiFntClose(void);
void KanjiFntFlush(s32 id);
void KanjiFntPrint();
u16 LoadTPage(void *, s32, s32, s32, s32, s32, s32);
void MulMatrix(MATRIX *a, MATRIX *b);
s32 NormalClip(s32 a, s32 b, s32 c);
s32 OpenEvent(u32, s32, s32, void (*)(void));
void OpenTIM(u32 *);
s32 OpenTh(void (*func)(void), uptr sp, s32 gp);
void PutDispEnv(void *disp);
void PutDrawEnv(void *draw);
TIM_IMAGE *ReadTIM(TIM_IMAGE *tim);
void ResetGraph(s32);
void ResetRCnt(u32);
MATRIX *RotMatrix(void *a, MATRIX *b);
void RotMatrixX(s32 angle, MATRIX *m);
void RotMatrixY(s32 angle, MATRIX *m);
void RotMatrixYXZ(SVECTOR *r, MATRIX *m);
void RotMatrixZ(s32 angle, MATRIX *m);
void RotMatrixZYX(void *a, MATRIX *b);
void ScaleMatrix(MATRIX *m, VECTOR *v);
void ScaleMatrixL(MATRIX *m, VECTOR *v);
void SetBackColor();
void *SetDefDispEnv(void *, s32, s32, s32, s32);
void *SetDefDrawEnv(void *, s32, s32, s32, s32);
void SetDrawTPage(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void SetFarColor(s32, s32, s32);
void SetGeomOffset(s32 x, s32 y);
void SetGeomScreen(s32);
void SetLineF3(void *p);
void SetRCnt(u32, s32, s32);
void SetRotMatrix();
void SetShadeTex(void *p, s32 tge);
void SetTransMatrix(void *m);
s32 SquareRoot0(s32 x);
void SsSetMVol(s32 l, s32 r);
void SsSetSerialAttr(s32 a, s32 b, s32 c);
void SsSetSerialVol(s32 a, s32 b, s32 c);
void SsSetTickMode(s32 tick_mode);
void SsStart(void);
void SsUtKeyOffV(s16 voice);
void SsUtKeyOnV(s16 ch, s16 vab, s16 prog, s16 tone, s16 note, s16 fine, s16 voll, s16 volr);
void SsUtSetVVol(s32 voice, s16 voll, s16 volr);
s16 SsVabOpenHead(char *name, s32 mode);
s16 SsVabTransBody(void *buf, s32 fd);
void SsVabTransCompleted(s32 immediate);
void StartRCnt(u32);
void VSync(s32 mode);
void VectorNormalS(VECTOR *v, s16 *out);
void gte_apply_matrixl(MATRIX *m, s32 x, s32 y, s32 z, s32 *ox, s32 *oy, s32 *oz);
void gte_rotate_z_matrix(MATRIX *m, s32 angle);
s32 memcmp(void *a, void *b, s32 size);
void memset(void *dst, s32 c, s32 n);
s32 open(char *name, s32 mode);
s32 ratan2(s32 y, s32 x);
char *strcat(char *dst, char *src);
s32 strlen(char *s);
s32 strncmp(const char *a, const char *b, s32 n);
s32 write(s32 fd, void *buf, s32 size);

#endif

#endif
