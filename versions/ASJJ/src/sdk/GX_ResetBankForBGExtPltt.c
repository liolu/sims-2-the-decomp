#include "m2c.h"
#include "nds_regs.h"

M2C_UNK resetBankForX_(M2C_UNK *);
extern M2C_UNK data_02145a56;

/* Library function: removes the VRAM bank of the background extended palettes of the main screen. */
void GX_ResetBankForBGExtPltt(void) {
    *(s32 *) REG_DISPCNT &= ~0x40000000;
    resetBankForX_(&data_02145a56);
}
