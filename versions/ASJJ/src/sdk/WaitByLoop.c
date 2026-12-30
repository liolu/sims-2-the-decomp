/* compiler: 2.0/sp1p5 -thumb */
#include "m2c.h"

/* Nintendo SDK library function: short wait by a loop. */
// clang-format off
asm void WaitByLoop(void)
{
    swi 3
    bx lr
}
// clang-format on
