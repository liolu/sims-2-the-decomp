/* compiler: 2.0/sp1p5 -thumb */
#include "m2c.h"

/* Nintendo SDK library function: LZ77 decompression reading through a callback and writing 16 bits at a time. */
// clang-format off
asm void LZ77UnCompReadByCallbackWrite16bit(void)
{
    swi 0x12
    bx lr
}
// clang-format on
