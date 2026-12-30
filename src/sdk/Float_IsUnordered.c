#include "m2c.h"

/* Returns 1 if one of the two 32-bit floats is a NaN, so they cannot be compared, otherwise 0. */
// clang-format off
asm void Float_IsUnordered(void) {
    mov r3, #0xff000000
    cmp r3, r0, lsl #0x1
    movlo r0, #0x1
    bxlo lr
    cmp r3, r1, lsl #0x1
    movlo r0, #0x1
    bxlo lr
    mov r0, #0x0
    bx lr
}
// clang-format on
