#include "globals.h"
#include "m2c.h"
#include "nds_regs.h"

M2C_UNK resetBankForX_(M2C_UNK *);

/* Removes the VRAM bank of the background extended palettes of the sub screen: clears bit 0x40000000 of 0x04001000
 * and gives the bank back to the processor. */
void GX_ResetBankForSubBGExtPltt(void) {
    *(s32 *) REG_DISPCNT_SUB &= ~0x40000000;
    resetBankForX_(&data_02145f3e);
}
