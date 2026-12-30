#include "globals.h"
#include "m2c.h"

M2C_UNK resetBankForX_(M2C_UNK *);

/* Library function: removes the VRAM banks of texture palettes. */
void GX_ResetBankForTexPltt(void) {
    resetBankForX_(&data_02145f32);
}
