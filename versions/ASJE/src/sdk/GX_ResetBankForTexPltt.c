#include "m2c.h"

M2C_UNK resetBankForX_(M2C_UNK *);
extern M2C_UNK data_02145df2;

/* Library function: removes the VRAM banks of texture palettes. */
void GX_ResetBankForTexPltt(void) {
    resetBankForX_(&data_02145df2);
}
