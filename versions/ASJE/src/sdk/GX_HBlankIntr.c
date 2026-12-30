/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* GX_VBlankIntr from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSDK/src/gx/gx.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned short u16;
typedef int s32;
typedef volatile u16 vu16;
typedef s32 BOOL;

/* Library function: enables or disables the HBlank interrupt of the display. */
s32 GX_HBlankIntr(BOOL enable) {
    s32 prev = (*(vu16 *) REG_DISPSTAT) & 16;
    if (enable) {
        (*(vu16 *) REG_DISPSTAT) |= 16;
    } else {
        (*(vu16 *) REG_DISPSTAT) &= ~16;
    }
    return prev;
}
