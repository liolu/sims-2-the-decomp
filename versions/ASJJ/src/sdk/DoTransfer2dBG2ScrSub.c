#include "m2c.h"

M2C_UNK GXS_LoadBG2Scr();

/* VRAM transfer queue task: copies the tile map of background 2 of the sub screen (source, offset and size
 * received as arguments) with GXS_LoadBG2Scr. */
void DoTransfer2dBG2ScrSub(void) {
    GXS_LoadBG2Scr();
}
