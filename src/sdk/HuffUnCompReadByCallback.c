/* compiler: 2.0/sp1p5 -thumb */
#include "m2c.h"

/* Nintendo SDK library function: Huffman decompression reading the data through a callback. */
// clang-format off
asm void HuffUnCompReadByCallback(void)
{
    swi 0x13
    bx lr
}
// clang-format on
