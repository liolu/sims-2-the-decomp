#include "m2c.h"

M2C_UNK GXS_LoadBG2Char();

/* VRAM transfer queue task: copies the tiles of background 2 of the sub screen (source, offset and size received
 * as arguments) with GXS_LoadBG2Char. */
void DoTransfer2dBG2CharSub(void) {
    GXS_LoadBG2Char();
}
