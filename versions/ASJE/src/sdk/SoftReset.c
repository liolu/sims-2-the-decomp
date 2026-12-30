/* compiler: 2.0/sp1p5 -thumb */
#include "m2c.h"

/* Nintendo SDK library function: restarts the program by software. */
// clang-format off
asm void SoftReset(void)
{
    swi 0
    bx lr
}
// clang-format on
