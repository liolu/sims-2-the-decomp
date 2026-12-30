/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK GX_EndLoadClearImage();
M2C_UNK GX_LoadClearImageColor(M2C_UNK, M2C_UNK);
M2C_UNK GX_BeginLoadClearImage();

/* VRAM transfer queue task: opens the bank, copies the colors of the 3D clear image with GX_LoadClearImageColor,
 * then gives the bank back to the display. */
void DoTransfer3dClearImageColor(M2C_UNK source, s32 offset, M2C_UNK size) {
    GX_BeginLoadClearImage();
    GX_LoadClearImageColor(source, size);
    GX_EndLoadClearImage();
}
