#include "m2c.h"

M2C_UNK GXS_LoadBG2Scr();

/* VRAM transfer queue task: copies the bitmap of background 2 of the sub screen (source, offset and size received
 * as arguments) with GXS_LoadBG2Bmp. */
void DoTransfer2dBG2BmpSub(void) {
    GXS_LoadBG2Scr();
}
