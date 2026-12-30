#include "m2c.h"

M2C_UNK GX_LoadBGPltt();

/* VRAM transfer queue task: copies the background palette of the main screen (source, offset and size received as
 * arguments) with GX_LoadBGPltt. */
void DoTransfer2dBGPlttMain(void) {
    GX_LoadBGPltt();
}
