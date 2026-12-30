/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Library function: writes the parameters of a DMA channel without disabling interrupts. */
void MIi_DmaSetParams_noInt(s32 dmaNo, s32 source, s32 dest, s32 control) {
    s32 *p;

    p                                        = (s32 *) (0x40000b0 + dmaNo * 12);
    *(s32 *) (0x4000000 + 0xb0 + dmaNo * 12) = source;
    p[1]                                     = dest;
    p[2]                                     = control;
}
