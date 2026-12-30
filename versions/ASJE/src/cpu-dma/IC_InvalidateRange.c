#include "m2c.h"

/* Library function: invalidates a range of the instruction cache. */
// clang-format off
asm void IC_InvalidateRange(void) {
    add r1, r1, r0
    bic r0, r0, #0x1f
L_02007aa8:
    mcr p15, 0, r0, c7, c5, 1
    add r0, r0, #0x20
    cmp r0, r1
    blt L_02007aa8
    bx lr
}
// clang-format on
