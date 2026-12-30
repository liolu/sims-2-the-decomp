/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Library function: returns the setting of memory protection region 2. */
// ASM: CP15 read: mrc p15, 0, r0, c6, c2, 0
// clang-format off
asm void OS_GetProtectionRegion2(void) {
    mrc p15, 0, r0, c6, c2, 0
    bx lr
}
// clang-format on
