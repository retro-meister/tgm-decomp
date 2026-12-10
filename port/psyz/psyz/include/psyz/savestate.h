#ifndef PSYZ_SAVESTATE_H
#define PSYZ_SAVESTATE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* libc2 rand() LCG state (4 bytes) */
unsigned int Psyz_RandGetState(void);
void Psyz_RandSetState(unsigned int state);

/* GTE registers */
size_t Psyz_GteStateSize(void);
void Psyz_GteSaveState(void* dst);
void Psyz_GteLoadState(const void* src);

/* libgs state */
size_t Psyz_GsStateSize(void);
void Psyz_GsSaveState(void* dst);
void Psyz_GsLoadState(const void* src);

/* libgpu sys.c & libgpu.c state */
size_t Psyz_GpuSysStateSize(void);
void Psyz_GpuSysSaveState(void* dst);
void Psyz_GpuSysLoadState(const void* src);
uint32_t Psyz_GpuGetStatus(void);
void Psyz_GpuSetStatus(uint32_t status);

/* Kernel events, root counters, interrupt masks and callbacks */
size_t Psyz_KernelStateSize(void);
void Psyz_KernelSaveState(void* dst);
void Psyz_KernelLoadState(const void* src);

/* SPU + libsnd state (acquires Psyz_AudioLock internally).
 * When include_ram is 0, skips the 512 KB SPU sample RAM (keeps capture
 * buffer + voice/reverb/register state). */
size_t Psyz_SpuStateSize(int include_ram);
void Psyz_SpuSaveState(void* dst, int include_ram);
void Psyz_SpuLoadState(const void* src, int include_ram);

size_t Psyz_SndStateSize(void);
void Psyz_SndSaveState(void* dst);
void Psyz_SndLoadState(const void* src);

/* Video renderer state (sdl3_gpu.c + sdl3_common.h + sdl3_draw.h) */
size_t Psyz_VideoStateSize(void);
void Psyz_VideoSaveState(void* dst);
void Psyz_VideoLoadState(const void* src);

/* Full VRAM (1024x512 RGBA8888 = 2,097,152 bytes) CPU readback / upload */
size_t Psyz_VramByteSize(void);
bool Psyz_VramSaveCpu(void* dst);
bool Psyz_VramLoadCpu(const void* src);

/* Fast GPU-to-GPU VRAM snapshot (no CPU readback or fence stall) */
bool Psyz_VramSaveGpu(void);
bool Psyz_VramLoadGpu(void);

#ifdef __cplusplus
}
#endif

#endif /* PSYZ_SAVESTATE_H */
