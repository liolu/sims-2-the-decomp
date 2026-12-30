#include "m2c.h"

M2C_UNK GX_LoadBG0Scr();

/* VRAM transfer queue task: copies the tile map of background 0 of the main screen (source, offset and size
 * received as arguments) with GX_LoadBG0Scr. */
void DoTransfer2dBG0ScrMain(void) {
    GX_LoadBG0Scr();
}
