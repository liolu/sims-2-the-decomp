/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Set(s8 *, M2C_UNK, M2C_UNK);
extern s8 *gStylus;
extern s8 gStylusState;

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: clears the stylus state gStylusState and points gStylus to it. */
__declspec(INIT) void __sinit_02112b30(void) {
    gStylus      = &gStylusState;
    gStylusState = 0;
    Mem_Set(&gStylusState + 2, 0, 0x28);
    Mem_Set(&gStylusState + 0x2A, 0, 0x20);
    Mem_Set(&gStylusState + 0x4A, 0, 0xC);
}
