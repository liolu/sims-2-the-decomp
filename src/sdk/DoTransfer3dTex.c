/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK GX_EndLoadTex();
M2C_UNK GX_LoadTex(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK GX_BeginLoadTex();

/* VRAM transfer queue task: opens the bank, copies a 3D texture with GX_LoadTex, then gives the bank back to the
 * display. */
void DoTransfer3dTex(M2C_UNK source, M2C_UNK offset, M2C_UNK size) {
    GX_BeginLoadTex();
    GX_LoadTex(source, offset, size);
    GX_EndLoadTex();
}
