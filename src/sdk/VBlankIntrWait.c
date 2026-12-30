/* compiler: 2.0/sp1p5 -thumb */
#include "m2c.h"

/* Nintendo SDK library function: waits for the VBlank interrupt. */
// clang-format off
asm void VBlankIntrWait(void)
{
    mov r2, #0
    swi 5
    bx lr
}
// clang-format on
