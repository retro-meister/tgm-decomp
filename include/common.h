#ifndef COMMON_H
#define COMMON_H

#ifdef __psyz
#include <psyz/types.h>
#else
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
#endif

#ifndef NULL
#define NULL ((void *)0)
#endif

#ifndef TRUE
#define TRUE 1
#endif

/* Shift-JIS text written as UTF-8. tools/sjis.py converts it before either
   compiler runs; this definition is only seen by editors and code browsers,
   and by a port build configured before the file used SJIS (re-run cmake). */
#if defined(__psyz) && !defined(__INTELLISENSE__)
#define SJIS(s) SJIS_text_not_converted_rerun_cmake
#else
#define SJIS(s) s
#endif

#ifndef FALSE
#define FALSE 0
#endif

#ifdef __psyz
#define BREAK(code) PortBreak(code)
#define IMPLICIT_ARG(x) x
#include "port_hw.h"
void PortBreak(int code);
#else
#define BREAK(code) __asm__ volatile("break " #code)
#define IMPLICIT_ARG(x)
typedef u32 uptr;
typedef s32 sptr;
#define HW_PTR(addr) (addr)
#define RAM_PTR(addr) (addr)
#define BIOS_TCB_TABLE (*(void **)0x110)
#define HW_ADDR(addr) (addr)
#define HW_PS1(ptr) ((u32)(ptr))
#define ROM_SET_BANK(n) (*(u16 *)0x1FB00000 = (n))
#define COUNTRY_ROM_ENTRY(sig) ((sig)0x1FB80000)
#endif

#endif
