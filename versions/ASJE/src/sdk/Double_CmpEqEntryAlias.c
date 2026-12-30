/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: soft-float double compare: one branch into the middle of _dcmpeq (+0x14)
extern void lbl_0210e8d0();

/* Simple jump to _dcmpeq: tests two 64-bit floats for equality through the processor flags. */
// clang-format off
asm void Double_CmpEqEntryAlias(void) {
    b lbl_0210e8d0
}
// clang-format on
