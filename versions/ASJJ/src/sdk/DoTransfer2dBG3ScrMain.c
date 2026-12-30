#include "m2c.h"

M2C_UNK GX_LoadBG3Scr();

/* VRAM transfer queue task: copies the tile map of background 3 of the main screen (source, offset and size
 * received as arguments) with GX_LoadBG3Scr. */
void DoTransfer2dBG3ScrMain(void) {
    GX_LoadBG3Scr();
}
