#include "m2c.h"

/* Library function: invalidates a range of the data cache. */
// clang-format off
asm void DC_InvalidateRange(void) {
    add r1, r1, r0
    bic r0, r0, #0x1f
L_020fae64:
    mcr p15, 0, r0, c7, c6, 1
    add r0, r0, #0x20
    cmp r0, r1
    blt L_020fae64
    bx lr
}
// clang-format on
