#include "m2c.h"

M2C_UNK GX_LoadBG3Char();

/* VRAM transfer queue task: copies the tiles of background 3 of the main screen (source, offset and size received
 * as arguments) with GX_LoadBG3Char. */
void DoTransfer2dBG3CharMain(void) {
    GX_LoadBG3Char();
}
