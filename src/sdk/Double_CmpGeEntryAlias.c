/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: soft-float double compare: one branch into the middle of _dcmpge (+0x14)
extern void lbl_0210ed48();

/* Simple jump to _dcmpge: greater-or-equal comparison of two 64-bit floats through the flags. */
// clang-format off
asm void Double_CmpGeEntryAlias(void) {
    b lbl_0210ed48
}
// clang-format on
