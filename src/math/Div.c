/* compiler: 2.0/sp1p5 -thumb */
#include "m2c.h"

/* Nintendo SDK library function: integer division through BIOS call 9. */
// clang-format off
asm void Div(void)
{
    swi 9
    bx lr
}
// clang-format on
