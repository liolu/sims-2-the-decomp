#include "m2c.h"

/* Checks that the sample count is not zero (loops forever otherwise) before entering the 16-bit FIR filter
 * Sound_FirFilter16. */
// clang-format off
asm void Sound_FirFilter16Entry(void) {
    cmp r2, #0x0
L_02001398:
    beq L_02001398
    mov ip, #0x10
    cmp ip, #0x10
L_020013a4:
    bne L_020013a4
}
// clang-format on
