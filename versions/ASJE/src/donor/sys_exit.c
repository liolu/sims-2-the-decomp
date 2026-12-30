/* compiler: 2.0/sp1p5 -O4,p -lang c99 -ipa file -inline on,noauto */
/* func_0203a2fc from battle-of-giants-dinosaurs/src/auto/func_0203a2fc.c (same code in another game of this workspace), reused
 * by tools/donor_match.py */
extern void sys_exit(void);

/* Asks the debugger to end the program: semihosting call 0x18 through the software interrupt 0x123456. */
// clang-format off
asm void sys_exit(void) {
    mov     r1, #0
    mov     r0, #0x18
    swi     0x123456
    mov     pc, lr
}
// clang-format on
