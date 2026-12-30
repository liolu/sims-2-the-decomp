/* Library function: CPU fill in 32-bit units. */
// clang-format off
#pragma cplusplus off
#pragma cplusplus off
asm void MIi_CpuClear32(void) {
    add ip, r1, r2
L_02000934:
    cmp r1, ip
    stmltia r1!, {r0}
    blt L_02000934
    bx lr
}
// clang-format on
