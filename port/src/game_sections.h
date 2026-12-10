#ifndef PORT_GAME_SECTIONS_H
#define PORT_GAME_SECTIONS_H

/* Forced-included into GAME_SOURCES (src/*.c) by port/CMakeLists.txt so all
 * mutable game globals land in dedicated contiguous sections, isolated from
 * SDL, PsyZ, libc, and port harness state. The matching PS1 build never sees
 * this header. */
#if defined(__clang__)
#if defined(__APPLE__)
#pragma clang section data="__DATA,__tgm_data" bss="__DATA,__tgm_bss"
#elif defined(_WIN32)
#pragma clang section data=".tgmdata$m" bss=".tgmbss$m"
#elif defined(__linux__)
#pragma clang section data=".tgmdata" bss=".tgmbss"
#endif
#endif

#endif
