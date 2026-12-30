#include "m2c.h"

M2C_UNK GX_LoadOBJPltt();

/* VRAM transfer queue task: copies the sprite palette of the main screen (source, offset and size received as
 * arguments) with GX_LoadOBJPltt. */
void DoTransfer2dObjPlttMain(void) {
    GX_LoadOBJPltt();
}
