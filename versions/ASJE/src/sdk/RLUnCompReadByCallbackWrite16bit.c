/* compiler: 2.0/sp1p5 -thumb */
#include "m2c.h"

/* Nintendo SDK library function: RLE decompression reading through a callback and writing 16 bits at a time. */
// clang-format off
asm void RLUnCompReadByCallbackWrite16bit(void)
{
    swi 0x15
    bx lr
}
// clang-format on
