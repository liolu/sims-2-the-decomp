#include "m2c.h"

M2C_UNK GX_LoadBG1Scr();

/* VRAM transfer queue task: copies the tile map of background 1 of the main screen (source, offset and size
 * received as arguments) with GX_LoadBG1Scr. */
void DoTransfer2dBG1ScrMain(void) {
    GX_LoadBG1Scr();
}
