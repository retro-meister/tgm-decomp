#ifndef GTEMAC_H
#define GTEMAC_H

/* Official Sony PsyQ inline_c.h GTE macros (using $t4/$12 scratch register). */

#define gte_ldv0(r0) __asm__ volatile( \
    "move $12, %0\n\t" \
    "lwc2 $0, 0($12)\n\t" \
    "lwc2 $1, 4($12)" \
    : : "r"(r0) : "$12", "$13", "$14", "$15")

#define gte_ldv1(r0) __asm__ volatile( \
    "move $12, %0\n\t" \
    "lwc2 $2, 0($12)\n\t" \
    "lwc2 $3, 4($12)" \
    : : "r"(r0) : "$12")

#define gte_ldv2(r0) __asm__ volatile( \
    "move $12, %0\n\t" \
    "lwc2 $4, 0($12)\n\t" \
    "lwc2 $5, 4($12)" \
    : : "r"(r0) : "$12")

#define gte_ldv3(r0, r1, r2) { \
    __asm__ volatile("move $12, %0" : : "r"(r0) : "$12"); \
    __asm__ volatile("move $13, %0" : : "r"(r1) : "$13"); \
    __asm__ volatile("move $14, %0" : : "r"(r2) : "$14"); \
    __asm__ volatile( \
        "lwc2 $0, 0($12)\n\t" \
        "lwc2 $1, 4($12)\n\t" \
        "lwc2 $2, 0($13)\n\t" \
        "lwc2 $3, 4($13)\n\t" \
        "lwc2 $4, 0($14)\n\t" \
        "lwc2 $5, 4($14)" \
        : : : "$12", "$13", "$14"); \
}

#define gte_ldrgb(r0) __asm__ volatile( \
    "move $12, %0\n\t" \
    "lwc2 $6, 0($12)" \
    : : "r"(r0) : "$12")

#define gte_lddp(r0) __asm__ volatile( \
    "mtc2 %0, $8" \
    : : "r"(r0))

#define gte_rtps() __asm__ volatile( \
    "nop\n\t" \
    "nop\n\t" \
    "cop2 0x0180001")

#define gte_rtpt() __asm__ volatile( \
    "nop\n\t" \
    "nop\n\t" \
    "cop2 0x0280030")

#define gte_nclip() __asm__ volatile( \
    "nop\n\t" \
    "nop\n\t" \
    "cop2 0x1400006")

#define gte_avsz3() __asm__ volatile( \
    "nop\n\t" \
    "nop\n\t" \
    "cop2 0x158002d")

#define gte_avsz4() __asm__ volatile( \
    "nop\n\t" \
    "nop\n\t" \
    "cop2 0x168002e")

#define gte_dpcs() __asm__ volatile( \
    "nop\n\t" \
    "nop\n\t" \
    "cop2 0x0780010")

#define gte_rtv0() __asm__ volatile( \
    "nop\n\t" \
    "nop\n\t" \
    "cop2 0x0486012")

#define gte_rtv0tr() __asm__ volatile( \
    "nop\n\t" \
    "nop\n\t" \
    "cop2 0x0480012")

#define gte_stsxy(r0) __asm__ volatile( \
    "move $12, %0\n\t" \
    "swc2 $14, 0($12)" \
    : : "r"(r0) : "$12", "memory")

#define gte_stsxy0(r0) __asm__ volatile( \
    "move $12, %0\n\t" \
    "swc2 $12, 0($12)" \
    : : "r"(r0) : "$12", "memory")

#define gte_stsxy1(r0) __asm__ volatile( \
    "move $12, %0\n\t" \
    "swc2 $13, 0($12)" \
    : : "r"(r0) : "$12", "memory")

#define gte_stsxy2(r0) __asm__ volatile( \
    "move $12, %0\n\t" \
    "swc2 $14, 0($12)" \
    : : "r"(r0) : "$12", "memory")

#define gte_stsxy3(r0, r1, r2) __asm__ volatile( \
    "move $12, %0\n\t" \
    "swc2 $12, 0($12)\n\t" \
    "move $12, %1\n\t" \
    "swc2 $13, 0($12)\n\t" \
    "move $12, %2\n\t" \
    "swc2 $14, 0($12)" \
    : : "r"(r0), "r"(r1), "r"(r2) : "$12", "memory")

#define gte_stsz(r0) __asm__ volatile( \
    "move $12, %0\n\t" \
    "swc2 $19, 0($12)" \
    : : "r"(r0) : "$12", "memory")

#define gte_stszotz(r0) __asm__ volatile( \
    "move $12, %0\n\t" \
    "mfc2 $13, $19\n\t" \
    "nop\n\t" \
    "sra $13, $13, 2\n\t" \
    "sw $13, 0($12)" \
    : : "r"(r0) : "$12", "$13", "memory")

#define gte_stsxy3_ft4(r0) __asm__ volatile( \
    "move $12, %0\n\t" \
    "swc2 $12, 8($12)\n\t" \
    "swc2 $13, 16($12)\n\t" \
    "swc2 $14, 24($12)" \
    : : "r"(r0) : "$12", "memory")

#define gte_stotz(r0) __asm__ volatile( \
    "move $12, %0\n\t" \
    "swc2 $7, 0($12)" \
    : : "r"(r0) : "$12", "memory")

#define gte_stopz(r0) __asm__ volatile( \
    "move $12, %0\n\t" \
    "swc2 $24, 0($12)" \
    : : "r"(r0) : "$12", "memory")

#define gte_strgb(r0) __asm__ volatile( \
    "move $12, %0\n\t" \
    "swc2 $22, 0($12)" \
    : : "r"(r0) : "$12", "memory")

#define gte_stflg(r0) __asm__ volatile( \
    "cfc2 %0, $31" \
    : "=r"(r0))

#define gte_SetRotMatrix(r0) __asm__ volatile( \
    "move $12, %0\n\t" \
    "lw $13, 0($12)\n\t" \
    "lw $14, 4($12)\n\t" \
    "ctc2 $13, $0\n\t" \
    "ctc2 $14, $1\n\t" \
    "lw $13, 8($12)\n\t" \
    "lw $14, 12($12)\n\t" \
    "lw $15, 16($12)\n\t" \
    "ctc2 $13, $2\n\t" \
    "ctc2 $14, $3\n\t" \
    "ctc2 $15, $4" \
    : : "r"(r0) : "$12", "$13", "$14", "$15")

#define gte_SetTransMatrix(r0) __asm__ volatile( \
    "move $12, %0\n\t" \
    "lw $13, 20($12)\n\t" \
    "lw $14, 24($12)\n\t" \
    "ctc2 $13, $5\n\t" \
    "ctc2 $14, $6\n\t" \
    "lw $13, 28($12)\n\t" \
    "ctc2 $13, $7" \
    : : "r"(r0) : "$12", "$13", "$14")

#define gte_stlvnl(r0) __asm__ volatile( \
    "move $12, %0\n\t" \
    "swc2 $25, 0($12)\n\t" \
    "swc2 $26, 4($12)\n\t" \
    "swc2 $27, 8($12)" \
    : : "r"(r0) : "$12", "memory")

#endif
