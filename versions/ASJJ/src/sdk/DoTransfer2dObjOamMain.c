#include "m2c.h"

M2C_UNK GX_LoadOAM();

/* VRAM transfer queue task: copies the sprite OAM attributes of the main screen (source, offset and size received
 * as arguments) with GX_LoadOAM. */
void DoTransfer2dObjOamMain(void) {
    GX_LoadOAM();
}
