#include "m2c.h"

/* Library function: restores the interrupt state. */
// clang-format off
asm void OS_RestoreInterrupts(void) {
    mrs r1, cpsr
    bic r2, r1, #0x80
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #0x80
    bx lr
}
// clang-format on
