/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK GXS_EndLoadOBJExtPltt();
M2C_UNK GXS_LoadOBJExtPltt(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK GXS_BeginLoadOBJExtPltt();

/* VRAM transfer queue task: copies an extended sprite palette of the sub screen (source, offset and size received
 * as arguments) with GXS_LoadOBJExtPltt between the opening and closing of the bank. */
void DoTransfer2dObjExtPlttSub(M2C_UNK srcData, M2C_UNK offset, M2C_UNK size) {
    GXS_BeginLoadOBJExtPltt();
    GXS_LoadOBJExtPltt(srcData, offset, size);
    GXS_EndLoadOBJExtPltt();
}
