#include "m2c.h"

M2C_UNK GX_LoadOBJ();

/* VRAM transfer queue task: copies the sprite tiles of the main screen (source, offset and size received as
 * arguments) with GX_LoadOBJ. */
void DoTransfer2dObjCharMain(void) {
    GX_LoadOBJ();
}
