#include "m2c.h"

M2C_UNK GX_LoadBG3Scr();

/* VRAM transfer queue task: copies the bitmap of background 3 of the main screen (source, offset and size received
 * as arguments) with GX_LoadBG3Bmp. */
void DoTransfer2dBG3BmpMain(void) {
    GX_LoadBG3Scr();
}
