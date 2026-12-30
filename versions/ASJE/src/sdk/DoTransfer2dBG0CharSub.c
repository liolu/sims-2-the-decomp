#include "m2c.h"

M2C_UNK GXS_LoadBG0Char();

/* VRAM transfer queue task: copies the tiles of background 0 of the sub screen (source, offset and size received
 * as arguments) with GXS_LoadBG0Char. */
void DoTransfer2dBG0CharSub(void) {
    GXS_LoadBG0Char();
}
