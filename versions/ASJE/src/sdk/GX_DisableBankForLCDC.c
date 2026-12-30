#include "m2c.h"

M2C_UNK disableBankForX_(M2C_UNK *);
extern M2C_UNK gGxVramState;

/* Turns off the VRAM banks given to direct processor access (LCDC) and probably returns their old mask, read from
 * gGxVramState. */
void GX_DisableBankForLCDC(void) {
    disableBankForX_(&gGxVramState);
}
