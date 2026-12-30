/* compiler: 2.0/sp1p5 -O4,p -lang c99 -ipa file -inline on,noauto */
/* Restores the registers and stack saved in the exception context, then jumps to the address of the chosen catch
 * block. */
// clang-format off
#pragma cplusplus off
#pragma ipa file
#pragma cplusplus off
#pragma ipa file
#pragma ipa file
asm void __TransferControl(void) {
    ldr r4, [r0, #0x2c]
    ldr r5, [r0, #0x30]
    ldr r6, [r0, #0x34]
    ldr r7, [r0, #0x38]
    ldr r8, [r0, #0x3c]
    ldr r9, [r0, #0x40]
    ldr r10, [r0, #0x44]
    ldr r11, [r0, #0x48]
    ldr sp, [r0, #0x5c]
    ldr r12, [r0, #0x64]
    sub sp, sp, r12
    mov pc, r2
}
// clang-format on
