#include "m2c.h"

/* Uses instructions the compiler never generates: written in assembly. */
extern void INITi_CpuClear32();
extern void MIi_UncompressBackward();
extern void do_autoload();
extern void init_cp15();
extern void NitroStartUp();
extern void _fp_init();
extern void __call_static_initializers();
extern char BuildInfo[];
extern char gScreen[];
extern char OS_IrqHandler[];
extern char main[];

/* Program entry point. */
// clang-format off
asm void Entry(void) {
    mov ip, #0x4000000
    str ip, [ip, #0x208]
    bl init_cp15
    mov r0, #0x13
    msr cpsr_c, r0
    ldr r0, =gScreen
    add r0, r0, #0x3fc0
    mov sp, r0
    mov r0, #0x12
    msr cpsr_c, r0
    ldr r0, =gScreen
    add r0, r0, #0x3fc0
    sub r0, r0, #0x40
    mov sp, r0
    ldr r1, =0x800
    sub r1, r0, r1
    mov r0, #0x1f
    msr cpsr_fsxc, r0
    sub sp, r1, #0x4
    mov r0, #0x0
    ldr r1, =gScreen
    mov r2, #0x4000
    bl INITi_CpuClear32
    mov r0, #0x0
    ldr r1, =0x5000000
    mov r2, #0x400
    bl INITi_CpuClear32
    mov r0, #0x200
    ldr r1, =0x7000000
    mov r2, #0x400
    bl INITi_CpuClear32
    ldr r1, =BuildInfo
    ldr r0, [r1, #0x14]
    bl MIi_UncompressBackward
    bl do_autoload
    ldr r0, =BuildInfo
    ldr r1, [r0, #0xc]
    ldr r2, [r0, #0x10]
    mov r0, #0x0
L_0200089c:
    cmp r1, r2
    strlo r0, [r1], #0x4
    blo L_0200089c
    ldr r1, =0x27fff9c
    str r0, [r1, #0x0]
    ldr r1, =gScreen
    add r1, r1, #0x3fc0
    add r1, r1, #0x3c
    ldr r0, =OS_IrqHandler
    str r0, [r1, #0x0]
    bl _fp_init
    bl NitroStartUp
    bl __call_static_initializers
    ldr r1, =main
    ldr lr, =0xffff0000
    bx r1
}
// clang-format on
