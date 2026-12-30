/* compiler: 2.0/sp1p5 -thumb */
#include "m2c.h"

/* Nintendo SDK library function: expands packed data to a larger bit width. */
// clang-format off
asm void BitUnPack(void)
{
    swi 0x10
    bx lr
}
// clang-format on
