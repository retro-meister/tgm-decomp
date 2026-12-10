# .bss of the hand-written task allocator (game_041578: Task_Init and the block
# pools). It sits at that file's place in the link order, between item/laser_block.c
# and screen/name_entry.c. Sizes run to the next referenced address.

.section .bss.g_task_pool_index,"aw",@nobits
.align 2
.globl g_task_pool_index
g_task_pool_index:
    .space 0x2

.section .bss.g_task_pool_count,"aw",@nobits
.align 1
.globl g_task_pool_count
g_task_pool_count:
    .space 0x2

.section .bss.g_task_sched_sp,"aw",@nobits
.align 2
.globl g_task_sched_sp
g_task_sched_sp:
    .space 0x4

.section .bss.g_task_current,"aw",@nobits
.align 2
.globl g_task_current
g_task_current:
    .space 0x4

.section .bss.g_task_active,"aw",@nobits
.align 2
.globl g_task_active
g_task_active:
    .space 0x14

.section .bss.g_task_free,"aw",@nobits
.align 2
.globl g_task_free
g_task_free:
    .space 0x14

.section .bss.g_task_pool_mem,"aw",@nobits
.align 2
.globl g_task_pool_mem
g_task_pool_mem:
    .space 0x220cc

