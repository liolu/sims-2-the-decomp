#include "m2c.h"

M2C_UNK GX_LoadBG2Scr();

/* VRAM transfer queue task: copies the tile map of background 2 of the main screen (source, offset and size
 * received as arguments) with GX_LoadBG2Scr. */
void DoTransfer2dBG2ScrMain(void) {
    GX_LoadBG2Scr();
}
