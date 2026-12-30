#include "m2c.h"
#include "nds_regs.h"

M2C_UNK resetBankForX_(M2C_UNK *);
extern M2C_UNK data_02145e00;

/* Library function: removes the VRAM bank of the sprite extended palettes of the sub screen. */
void GX_ResetBankForSubOBJExtPltt(void) {
    *(s32 *) REG_DISPCNT_SUB &= ~0x80000000;
    resetBankForX_(&data_02145e00);
}
