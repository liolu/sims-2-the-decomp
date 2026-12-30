#include "m2c.h"

/* Library function: writes a range of the data cache back to memory. */
// clang-format off
asm void DC_StoreRange(void) {
    add r1, r1, r0
    bic r0, r0, #0x1f
L_02007a50:
    mcr p15, 0, r0, c7, c10, 1
    add r0, r0, #0x20
    cmp r0, r1
    blt L_02007a50
    bx lr
}
// clang-format on
