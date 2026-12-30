/* compiler: 2.0/sp1p5 -thumb */
#include "m2c.h"

/* Nintendo SDK library function: LZ77 decompression writing 8 bits at a time. */
// clang-format off
asm void LZ77UnCompReadNormalWrite8bit(void)
{
    swi 0x11
    bx lr
}
// clang-format on
