/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK View3D_UpdateViewMtx();

/* Updates the view matrix if needed and returns its address (view +0x70). */
s32 View3D_GetViewMtx(s32 view) {
    View3D_UpdateViewMtx();
    return view + 0x70;
}
