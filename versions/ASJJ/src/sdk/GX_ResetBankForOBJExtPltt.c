#include "m2c.h"
#include "nds_regs.h"

M2C_UNK resetBankForX_(M2C_UNK *);
extern M2C_UNK data_02145a58;

/* Library function: removes the VRAM bank of the sprite extended palettes of the main screen. */
void GX_ResetBankForOBJExtPltt(void) {
    *(s32 *) REG_DISPCNT &= ~0x80000000;
    resetBankForX_(&data_02145a58);
}
