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

#endif
