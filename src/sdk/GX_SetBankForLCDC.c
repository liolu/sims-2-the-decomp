#include "engine.h"
#include "m2c.h"

void GX_VRAMCNT_SetLCDC_(M2C_UNK);

extern u16 gGxVramState;

/* Library function: assigns VRAM banks to direct processor access (LCDC). */
void GX_SetBankForLCDC(s32 banks) {
    gGxVramState |= banks;
    GX_VRAMCNT_SetLCDC_(banks);
}
