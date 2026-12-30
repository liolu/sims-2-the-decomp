/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK NNS_G3dGlbSetBaseScale(M2C_UNK *);
M2C_UNK NNS_G3dGlbSetBaseTrans(M2C_UNK *);
M2C_UNK NNS_G3dGlbFlushP();
M2C_UNK NNS_G3dGeFlushBuffer();
M2C_UNK MTX_Identity33_(M2C_UNK *);
extern M2C_UNK gVec3Zero;
extern M2C_UNK gVec3One;
extern M2C_UNK NNS_G3dGlb;
extern M2C_UNK data_027e1ec8;

/* Ends the frame's 3D rendering: resets the base matrix to identity, flushes the command buffer and clears the
 * frame-in-progress flag. */
void Render3D_EndFrame(Renderer3D *renderer) {
    MTX_Identity33_(&data_027e1ec8);
    M2C_FIELD(&NNS_G3dGlb, s32 *, 0xFC) = (s32) (M2C_FIELD(&NNS_G3dGlb, s32 *, 0xFC) & ~0xA4);
    NNS_G3dGlbSetBaseTrans(&gVec3Zero);
    NNS_G3dGlbSetBaseScale(&gVec3One);
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    renderer->stateFlags = (u16) (renderer->stateFlags & ~4);
}
