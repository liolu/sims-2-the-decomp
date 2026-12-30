/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK GX_EndLoadOBJExtPltt();
M2C_UNK GX_LoadOBJExtPltt(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK GX_BeginLoadOBJExtPltt();

/* Library function: transfers data to the main engine 2D object extended palette. */
void DoTransfer2dObjExtPlttMain(M2C_UNK source, M2C_UNK offset, M2C_UNK size) {
    GX_BeginLoadOBJExtPltt();
    GX_LoadOBJExtPltt(source, offset, size);
    GX_EndLoadOBJExtPltt();
}
