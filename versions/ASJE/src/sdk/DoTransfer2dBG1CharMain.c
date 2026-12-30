#include "m2c.h"

M2C_UNK GX_LoadBG1Char();

/* VRAM transfer queue task: copies the tiles of background 1 of the main screen (source, offset and size received
 * as arguments) with GX_LoadBG1Char. */
void DoTransfer2dBG1CharMain(void) {
    GX_LoadBG1Char();
}
