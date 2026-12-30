#include "m2c.h"

M2C_UNK resetBankForX_(M2C_UNK *);
extern M2C_UNK data_02145a50;

/* Library function: removes the VRAM banks of textures. */
void GX_ResetBankForTex(void) {
    resetBankForX_(&data_02145a50);
}
