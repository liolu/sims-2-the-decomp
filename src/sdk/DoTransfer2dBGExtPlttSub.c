/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK GXS_EndLoadBGExtPltt();
M2C_UNK GXS_LoadBGExtPltt(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK GXS_BeginLoadBGExtPltt();

/* VRAM transfer queue task: copies an extended background palette of the sub screen (source, offset and size
 * received as arguments) with GXS_LoadBGExtPltt between the opening and closing of the bank. */
void DoTransfer2dBGExtPlttSub(M2C_UNK srcData, M2C_UNK offset, M2C_UNK size) {
    GXS_BeginLoadBGExtPltt();
    GXS_LoadBGExtPltt(srcData, offset, size);
    GXS_EndLoadBGExtPltt();
}
