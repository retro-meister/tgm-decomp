#ifndef PORT_HW_H
#define PORT_HW_H

/* Port build only. The arcade board's 0x1F000000-0x1FFFFFFF page (fixed ROM,
 * banked ROM window, scratchpad, board registers, country ROM) is one host
 * buffer. HW_PTR turns a constant address in that page into a host pointer,
 * HW_ADDR does the same for a value computed at run time, and HW_PS1 goes
 * back from a host pointer to the board address the game compares against. */

#include <stdint.h>

typedef uintptr_t uptr;
typedef intptr_t sptr;

#define HW_BASE 0x1F000000u
#define HW_SIZE 0x01000000u

extern unsigned char port_hw_mem[HW_SIZE];

#define HW_PTR(addr) (port_hw_mem + ((addr) - HW_BASE))

/* The board's 8 MB of main RAM, for the fixed addresses the game uses as
 * buffers (load buffer, frame buffers, process table, heap). */
#define RAM_BASE 0x80000000u
#define RAM_SIZE 0x00800000u

extern unsigned char port_ram_mem[RAM_SIZE + 0x1000];

#define RAM_PTR(addr) (port_ram_mem + ((addr) - RAM_BASE))

/* The BIOS keeps a pointer to its thread control blocks at 0x110. The game
 * writes a status register value into three of them; the port's threads do
 * not use it, so the writes go to a spare buffer. */
extern unsigned char port_bios_tcb[4 * 0xC0];

#define BIOS_TCB_TABLE ((void *)port_bios_tcb)

uptr PortHwAddr(u32 addr);
u32 PortHwPs1(const void *ptr);
void PortRomSetBank(int bank);
void PortCountryRomEntry();

#define HW_ADDR(addr) PortHwAddr(addr)
#define HW_PS1(ptr) PortHwPs1(ptr)
#define ROM_SET_BANK(n) PortRomSetBank(n)
#define COUNTRY_ROM_ENTRY(sig) ((sig)PortCountryRomEntry)

#endif
