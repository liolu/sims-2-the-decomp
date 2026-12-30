/* Startup routine that fills with the value oid a memory area starting at arg1 over arg2 bytes, word by word. */
// clang-format off
#pragma cplusplus off
#pragma cplusplus off
asm void INITi_CpuClear32(void) {
    add ip, r1, r2
L_02000934:
    cmp r1, ip
    stmltia r1!, {r0}
    blt L_02000934
    bx lr
}
// clang-format on
