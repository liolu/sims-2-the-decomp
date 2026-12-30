#include "m2c.h"

/* Checks that there are at least 16 samples (loops forever otherwise) before entering the 8-bit FIR filter
 * Sound_FirFilter8. */
// clang-format off
asm void Sound_FirFilter8Entry(void) {
    cmp r2, #0x10
L_020015fc:
    blt L_020015fc
    mov ip, #0x10
    cmp ip, #0x10
L_02001608:
    bne L_02001608
}
// clang-format on
