/* compiler: 2.0/sp1p5 -thumb */
#include "m2c.h"

/* Zeroes 36 bytes at the address received, in blocks of three registers; used for 3x3 matrices. */
// clang-format off
asm void MI_Zero36B(void) {
    mov r1, #0x0
    mov r2, #0x0
    mov r3, #0x0
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    bx lr
}
// clang-format on
