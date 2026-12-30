/* compiler: 1.2/sp2p3  */
#include "m2c.h"

/* Library function: writes the master brightness brightness to the register reg. */
void GXx_SetMasterBrightness_(s16 *reg, s32 brightness) {
    if (brightness == 0) {
        *reg = 0;
        return;
    }
    if (brightness > 0) {
        *reg = brightness | 0x4000;
        return;
    }
    *reg = (0 - brightness) | 0x8000;
}
