#include "m2c.h"

M2C_UNK GX_LoadBG0Char();

/* VRAM transfer queue task: copies the tiles of background 0 of the main screen (source, offset and size received
 * as arguments) with GX_LoadBG0Char. */
void DoTransfer2dBG0CharMain(void) {
    GX_LoadBG0Char();
}
