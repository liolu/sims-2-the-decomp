#include "m2c.h"

M2C_UNK GXS_LoadBG0Scr();

/* VRAM transfer queue task: copies the tile map of background 0 of the sub screen (source, offset and size
 * received as arguments) with GXS_LoadBG0Scr. */
void DoTransfer2dBG0ScrSub(void) {
    GXS_LoadBG0Scr();
}
