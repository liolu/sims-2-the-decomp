/* compiler: 2.0/sp1p5 -thumb */
#include "m2c.h"

/* Nintendo SDK library function: fast copy or fill of memory by words. */
// clang-format off
asm void CpuFastSet(void)
{
    swi 0xc
    bx lr
}
// clang-format on
