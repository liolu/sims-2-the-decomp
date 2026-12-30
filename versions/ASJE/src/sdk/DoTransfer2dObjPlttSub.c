#include "m2c.h"

M2C_UNK GXS_LoadOBJPltt();

/* VRAM transfer queue task: copies the sprite palette of the sub screen (source, offset and size received as
 * arguments) with GXS_LoadOBJPltt. */
void DoTransfer2dObjPlttSub(void) {
    GXS_LoadOBJPltt();
}
