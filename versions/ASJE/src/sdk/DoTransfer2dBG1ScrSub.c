#include "m2c.h"

M2C_UNK GXS_LoadBG1Scr();

/* VRAM transfer queue task: copies the tile map of background 1 of the sub screen (source, offset and size
 * received as arguments) with GXS_LoadBG1Scr. */
void DoTransfer2dBG1ScrSub(void) {
    GXS_LoadBG1Scr();
}
