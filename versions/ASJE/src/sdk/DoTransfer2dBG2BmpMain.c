#include "m2c.h"

M2C_UNK GX_LoadBG2Scr();

/* VRAM transfer queue task: copies the bitmap of background 2 of the main screen (source, offset and size received
 * as arguments) with GX_LoadBG2Bmp. */
void DoTransfer2dBG2BmpMain(void) {
    GX_LoadBG2Scr();
}
