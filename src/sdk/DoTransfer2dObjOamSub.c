#include "m2c.h"

M2C_UNK GXS_LoadOAM();

/* VRAM transfer queue task: copies the sprite OAM attributes of the sub screen (source, offset and size received
 * as arguments) with GXS_LoadOAM. */
void DoTransfer2dObjOamSub(void) {
    GXS_LoadOAM();
}
