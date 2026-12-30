#include "m2c.h"

/* Library function: returns the processor mode. */
// clang-format off
asm void OS_GetProcMode(void) {
    mrs r0, cpsr
    and r0, r0, #0x1f
    bx lr
}
// clang-format on
