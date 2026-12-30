#include "m2c.h"

extern u8 gHBlankEffect;

/* Per-line callback: writes the edges of line scanLine, read from gHBlankEffect, to the horizontal window
 * registers of the secondary screen. */
void CAlienAutopsy_HBlankSetWindows(s32 scanLine) {
    u32 *tbl                    = *(u32 **) &gHBlankEffect;
    *(volatile u32 *) 0x4001040 = tbl[scanLine];
}
