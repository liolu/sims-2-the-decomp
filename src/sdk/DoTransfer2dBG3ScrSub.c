#include "m2c.h"

M2C_UNK GXS_LoadBG3Scr();

/* VRAM transfer queue task: copies the tile map of background 3 of the sub screen (source, offset and size
 * received as arguments) with GXS_LoadBG3Scr. */
void DoTransfer2dBG3ScrSub(void) {
    GXS_LoadBG3Scr();
}
