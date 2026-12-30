/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK GX_EndLoadBGExtPltt();
M2C_UNK GX_LoadBGExtPltt(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK GX_BeginLoadBGExtPltt();

/* Library function: transfers data to the main engine 2D background extended palette. */
void DoTransfer2dBGExtPlttMain(M2C_UNK source, M2C_UNK offset, M2C_UNK size) {
    GX_BeginLoadBGExtPltt();
    GX_LoadBGExtPltt(source, offset, size);
    GX_EndLoadBGExtPltt();
}
