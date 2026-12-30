#include "m2c.h"

M2C_UNK GXS_LoadOBJ();

/* VRAM transfer queue task: copies the sprite tiles of the sub screen (source, offset and size received as
 * arguments) with GXS_LoadOBJ. */
void DoTransfer2dObjCharSub(void) {
    GXS_LoadOBJ();
}
