/* compiler: 2.0/sp1p5 -thumb */
#include "m2c.h"

/* Nintendo SDK library function: halts the processor until an interrupt. */
// clang-format off
asm void Halt(void)
{
    swi 6
    bx lr
}
// clang-format on
