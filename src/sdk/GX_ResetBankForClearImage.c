#include "globals.h"
#include "m2c.h"

M2C_UNK resetBankForX_(M2C_UNK *);

/* Library function: removes the VRAM bank of the 3D clear image. */
void GX_ResetBankForClearImage(void) {
    resetBankForX_(&data_02145f34);
}
