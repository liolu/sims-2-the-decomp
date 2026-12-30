/* compiler: 2.0/sp1p5 -O4,p -lang c99 -ipa file -inline on,noauto */

typedef unsigned int u32;
// clang-format on

/* Library function: busy wait of about count cycles. */
// clang-format off
asm void OS_SpinWait(register u32 count) {
loop:
    subs count, count, #0x4
    bhs loop
    bx lr
}
