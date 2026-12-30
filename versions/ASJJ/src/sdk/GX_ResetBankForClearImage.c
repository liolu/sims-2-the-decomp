#include "m2c.h"

M2C_UNK resetBankForX_(M2C_UNK *);
extern M2C_UNK data_02145a54;

/* Library function: removes the VRAM bank of the 3D clear image. */
void GX_ResetBankForClearImage(void) {
    resetBankForX_(&data_02145a54);
}
