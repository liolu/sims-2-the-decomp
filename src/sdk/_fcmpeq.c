/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Tests two 32-bit floats for equality and leaves the result in the processor flags. */
// ASM: soft-float compare: result returned in the CPSR flags (r0 never written)
// clang-format off
asm void _fcmpeq(void) {
    mov r3, #0xff000000
    cmp r3, r0, lsl #0x1
    bhs L_0210e5ec
    movs r2, #0x1
    bx lr
L_0210e5ec:
    cmp r3, r1, lsl #0x1
    bhs L_0210e5fc
    movs r2, #0x1
    bx lr
L_0210e5fc:
    orr r3, r0, r1
    movs r3, r3, lsl #0x1
    bxeq lr
    cmp r0, r1
    bx lr
}
// clang-format on
