/* Coroutine stack switch for coro.c.
 *
 * void PortCoroSwitchStacks(void **save, void *to)
 *   Pushes the callee-saved registers, stores the stack pointer to *save,
 *   switches to the stack pointer `to` and pops the registers saved there.
 * void PortCoroBoot(void)
 *   Where a new coroutine's first switch returns to: calls entry(arg) from
 *   the two registers coro.c put in its initial frame. */

#if defined(__APPLE__)
#define SYM(x) _##x
#else
#define SYM(x) x
#endif

#if defined(__aarch64__)

    .text
    .p2align 2
    .globl SYM(PortCoroSwitchStacks)
SYM(PortCoroSwitchStacks):
    sub sp, sp, #176
    stp x19, x20, [sp, #0]
    stp x21, x22, [sp, #16]
    stp x23, x24, [sp, #32]
    stp x25, x26, [sp, #48]
    stp x27, x28, [sp, #64]
    stp x29, x30, [sp, #80]
    stp d8, d9, [sp, #96]
    stp d10, d11, [sp, #112]
    stp d12, d13, [sp, #128]
    stp d14, d15, [sp, #144]
    mov x2, sp
    str x2, [x0]
    mov sp, x1
    ldp x19, x20, [sp, #0]
    ldp x21, x22, [sp, #16]
    ldp x23, x24, [sp, #32]
    ldp x25, x26, [sp, #48]
    ldp x27, x28, [sp, #64]
    ldp x29, x30, [sp, #80]
    ldp d8, d9, [sp, #96]
    ldp d10, d11, [sp, #112]
    ldp d12, d13, [sp, #128]
    ldp d14, d15, [sp, #144]
    add sp, sp, #176
    ret

    .p2align 2
    .globl SYM(PortCoroBoot)
SYM(PortCoroBoot):
    mov x0, x19
    blr x20
    bl SYM(PortCoroBootFail)
    brk #0

#elif defined(__x86_64__) && defined(_WIN32)

    .text
    .p2align 4
    .globl PortCoroSwitchStacks
PortCoroSwitchStacks:
    pushq %rbp
    pushq %rbx
    pushq %rdi
    pushq %rsi
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
    subq $168, %rsp
    movaps %xmm6, 0(%rsp)
    movaps %xmm7, 16(%rsp)
    movaps %xmm8, 32(%rsp)
    movaps %xmm9, 48(%rsp)
    movaps %xmm10, 64(%rsp)
    movaps %xmm11, 80(%rsp)
    movaps %xmm12, 96(%rsp)
    movaps %xmm13, 112(%rsp)
    movaps %xmm14, 128(%rsp)
    movaps %xmm15, 144(%rsp)
    movq %rsp, (%rcx)
    movq %rdx, %rsp
    movaps 0(%rsp), %xmm6
    movaps 16(%rsp), %xmm7
    movaps 32(%rsp), %xmm8
    movaps 48(%rsp), %xmm9
    movaps 64(%rsp), %xmm10
    movaps 80(%rsp), %xmm11
    movaps 96(%rsp), %xmm12
    movaps 112(%rsp), %xmm13
    movaps 128(%rsp), %xmm14
    movaps 144(%rsp), %xmm15
    addq $168, %rsp
    popq %r15
    popq %r14
    popq %r13
    popq %r12
    popq %rsi
    popq %rdi
    popq %rbx
    popq %rbp
    ret

    .p2align 4
    .globl PortCoroBoot
PortCoroBoot:
    movq %r12, %rcx
    andq $-16, %rsp
    subq $32, %rsp
    callq *%r13
    callq PortCoroBootFail
    ud2

#elif defined(__x86_64__)

    .text
    .p2align 4
    .globl SYM(PortCoroSwitchStacks)
SYM(PortCoroSwitchStacks):
    pushq %rbp
    pushq %rbx
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
    movq %rsp, (%rdi)
    movq %rsi, %rsp
    popq %r15
    popq %r14
    popq %r13
    popq %r12
    popq %rbx
    popq %rbp
    ret

    .p2align 4
    .globl SYM(PortCoroBoot)
SYM(PortCoroBoot):
    movq %r12, %rdi
    andq $-16, %rsp
    callq *%r13
    callq SYM(PortCoroBootFail)
    ud2

#else
#error "no coroutine switch for this architecture"
#endif

#if defined(__ELF__)
    .section .note.GNU-stack, "", %progbits
#endif
