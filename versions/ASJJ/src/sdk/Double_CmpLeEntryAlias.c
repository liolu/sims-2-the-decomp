/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: soft-float double compare: one branch into the middle of _dcmple (+0x14)
extern void lbl_0210e68c();

/* Simple jump to _dcmple: less-or-equal comparison of two 64-bit floats through the flags. */
// clang-format off
asm void Double_CmpLeEntryAlias(void) {
    b lbl_0210e68c
}
// clang-format on
