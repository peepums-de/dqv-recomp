@ The Thor's native build: the game's threads as fibers (plat_posix.cpp).
@ A fiber that is not running keeps its callee-saved registers on its own
@ stack: d8-d15, r4-r11, lr (lowest address first), its sp saved by the switch.
    .syntax unified
    .arch armv7-a
    .fpu vfpv3-d16
    .text
    .arm

@ void dq_fiber_switch(void** save_sp, void* load_sp)
    .global dq_fiber_switch
    .type dq_fiber_switch, %function
dq_fiber_switch:
    push {r4-r11, lr}
    vpush {d8-d15}
    str sp, [r0]
    mov sp, r1
    vpop {d8-d15}
    pop {r4-r11, lr}
    bx lr
    .size dq_fiber_switch, .-dq_fiber_switch

@ A new fiber's first switch returns here, r4 = its Fiber
    .global dq_fiber_boot
    .type dq_fiber_boot, %function
dq_fiber_boot:
    mov r0, r4
    mov r11, #0
    mov lr, #0
    blx dq_fiber_start
    .size dq_fiber_boot, .-dq_fiber_boot

    .section .note.GNU-stack,"",%progbits
