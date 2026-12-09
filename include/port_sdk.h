#ifndef PORT_SDK_H
#define PORT_SDK_H

#include <psyz.h>
#include <libapi.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include <libspu.h>
#include <libsnd.h>

#define KanjiFntPrint(...) KanjiFntPrint(-1, __VA_ARGS__)
#define KanjiFntClose() KanjiFntClose(-1)

/* The game waits for the next frame by polling DrawSync(1); the port ends
 * the frame there (port/src/frame.c). */
int PortDrawSync(int mode);
#define DrawSync(mode) PortDrawSync(mode)

/* PsyZ's GsInitGraph leaves out libgs's matrices; the port's version
 * (port/src/libgs.c) sets them up after calling it. */
void PortGsInitGraph(unsigned short x, unsigned short y, unsigned short intmode,
                     unsigned short dith, unsigned short vrammode);
#define GsInitGraph PortGsInitGraph

/* Clearing a frame buffer's ordering table also frees the model primitives
 * linked into it (port/src/model.c). */
void PortClearOTagR(OT_TYPE *ot, s32 n);
#define ClearOTagR(ot, n) PortClearOTagR(ot, n)

/* Frame capture and other test switches (port/src/testmode.c). */
void PortDrawOTag(OT_TYPE *ot);
#define DrawOTag(ot) PortDrawOTag(ot)

/* libgs internals the game calls directly (port/src/libgs.c). */
void gte_apply_matrixl(MATRIX *m, s32 x, s32 y, s32 z, s32 *ox, s32 *oy,
                       s32 *oz);
void gte_rotate_z_matrix(MATRIX *m, s32 angle);

#endif
