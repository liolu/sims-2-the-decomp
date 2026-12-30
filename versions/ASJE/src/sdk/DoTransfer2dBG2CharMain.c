#include "m2c.h"

M2C_UNK GX_LoadBG2Char();

/* VRAM transfer queue task: copies the tiles of background 2 of the main screen (source, offset and size received
 * as arguments) with GX_LoadBG2Char. */
void DoTransfer2dBG2CharMain(void) {
    GX_LoadBG2Char();
}
