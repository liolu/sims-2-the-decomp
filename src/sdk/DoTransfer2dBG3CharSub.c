#include "m2c.h"

M2C_UNK GXS_LoadBG3Char();

/* VRAM transfer queue task: copies the tiles of background 3 of the sub screen (source, offset and size received
 * as arguments) with GXS_LoadBG3Char. */
void DoTransfer2dBG3CharSub(void) {
    GXS_LoadBG3Char();
}
