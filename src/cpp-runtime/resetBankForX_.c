/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK GX_VRAMCNT_SetLCDC_(u16);
extern u16 gGxVramState;

/* Library function: releases the VRAM banks assigned to some use. */
u16 resetBankForX_(u16 *bankPtr) {
    u16 temp_r4;

    temp_r4  = *bankPtr;
    *bankPtr = 0;
    gGxVramState |= temp_r4;
    GX_VRAMCNT_SetLCDC_(temp_r4);
    return temp_r4;
}
