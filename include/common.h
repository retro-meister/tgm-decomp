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

#ifndef FALSE
#define FALSE 0
#endif

#ifdef __psyz
#define BREAK(code) PortBreak(code)
#define IMPLICIT_ARG(x) x
void PortBreak(int code);
#else
#define BREAK(code) __asm__ volatile("break " #code)
#define IMPLICIT_ARG(x)
#endif

#endif
