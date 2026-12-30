/* compiler: 2.0/sp1p5 -thumb */
#include "m2c.h"

/* Nintendo SDK library function: returns the remainder of a division through the BIOS call. */
// clang-format off
asm void Mod(void)
{
    swi 9
    add r0, r1, #0
    bx lr
}
// clang-format on
