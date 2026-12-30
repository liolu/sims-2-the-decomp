#include "m2c.h"

M2C_UNK GXS_LoadBGPltt();

/* VRAM transfer queue task: copies the background palette of the sub screen (source, offset and size received as
 * arguments) with GXS_LoadBGPltt. */
void DoTransfer2dBGPlttSub(void) {
    GXS_LoadBGPltt();
}
