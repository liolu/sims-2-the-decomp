#include "m2c.h"

/* Library function: disables interrupts. */
// clang-format off
asm void OS_DisableInterrupts(void) {
    mrs r0, cpsr
    orr r1, r0, #0x80
    msr cpsr_c, r1
    and r0, r0, #0x80
    bx lr
}
// clang-format on
