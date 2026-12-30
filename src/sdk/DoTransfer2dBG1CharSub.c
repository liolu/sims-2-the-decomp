#include "m2c.h"

M2C_UNK GXS_LoadBG1Char();

/* VRAM transfer queue task: copies the tiles of background 1 of the sub screen (source, offset and size received
 * as arguments) with GXS_LoadBG1Char. */
void DoTransfer2dBG1CharSub(void) {
    GXS_LoadBG1Char();
}
