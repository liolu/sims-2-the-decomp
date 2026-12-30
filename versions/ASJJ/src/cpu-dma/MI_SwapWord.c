#include "m2c.h"

/* Library function: atomically swaps a word in memory. */
// clang-format off
asm void MI_SwapWord(void) {
    swp r0, r0, [r1]
    bx lr
}
// clang-format on
