/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK View3D_UpdateProjection();

/* Updates the projection matrix if needed and returns its address (view +0xB0). */
s32 View3D_GetProjectionMtx(s32 view) {
    View3D_UpdateProjection();
    return view + 0xB0;
}
