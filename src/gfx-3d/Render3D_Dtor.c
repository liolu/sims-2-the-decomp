/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK View3D_Dtor(s32);
M2C_UNK NNS_G3dGeReleaseBuffer();

/* Destructor of the 3D engine: releases the geometry command buffer and destroys the 3D view. */
s32 Render3D_Dtor(s32 renderer) {
    NNS_G3dGeReleaseBuffer();
    View3D_Dtor(renderer);
    return renderer;
}
