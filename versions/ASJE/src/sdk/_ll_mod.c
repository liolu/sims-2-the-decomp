/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: 64-bit division runtime (signed remainder): branches into the middle of _ll_sdiv (_ll_sdiv + 0x10)
extern void lbl_0210f7dc();

/* Returns the remainder of the signed division of two 64-bit integers, using the common software division. */
// clang-format off
asm void _ll_mod(void) {
    stmdb sp!, {r4, r5, r6, r7, r11, r12, lr}
    mov r4, r1
    orr r4, r4, #0x1
    b lbl_0210f7dc
}
// clang-format on
