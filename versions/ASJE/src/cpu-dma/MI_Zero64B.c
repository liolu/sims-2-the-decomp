/* compiler: 2.0/sp1p5 -thumb */
#include "m2c.h"

/* Zeroes 64 bytes at the address received, in blocks of registers; used for 4x4 matrices. */
// clang-format off
asm void MI_Zero64B(void) {
    mov r1, #0x0
    mov r2, #0x0
    stmia r0!, {r1, r2}
    mov r3, #0x0
    stmia r0!, {r1, r2}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    bx lr
}
// clang-format on
