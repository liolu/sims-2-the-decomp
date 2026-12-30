/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK GX_EndLoadTexPltt();
M2C_UNK GX_LoadTexPltt(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK GX_BeginLoadTexPltt();

/* VRAM transfer queue task: opens the bank, copies a 3D texture palette with GX_LoadTexPltt, then gives the bank
 * back to the display. */
void DoTransfer3dTexPltt(M2C_UNK source, M2C_UNK offset, M2C_UNK size) {
    GX_BeginLoadTexPltt();
    GX_LoadTexPltt(source, offset, size);
    GX_EndLoadTexPltt();
}
