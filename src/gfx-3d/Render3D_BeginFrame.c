/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

s32 View3D_GetProjectionMtx(void *);
s32 View3D_GetViewMtx(void *);
M2C_UNK MTX_Copy44To43_(s32, M2C_UNK *);
M2C_UNK G3X_Reset();
M2C_UNK MI_Copy64B(s32, M2C_UNK *);
extern M2C_UNK NNS_G3dGlb;
extern M2C_UNK data_027e1e14;
extern M2C_UNK data_027e1e58;

/* Begins the frame's 3D rendering: resets the engine, sends the projection and view matrices and resets the
 * polygon id (+0x78C). */
u32 Render3D_BeginFrame(Renderer3D *renderer) {
    u32 inFrame;

    inFrame = (u32) (renderer->stateFlags << 0x1D) >> 0x1F;
    if (inFrame != 0) {
        return inFrame;
    }
    G3X_Reset();
    MI_Copy64B(View3D_GetProjectionMtx(renderer), &data_027e1e14);
    M2C_FIELD(&NNS_G3dGlb, s32 *, 0xFC) = (s32) (M2C_FIELD(&NNS_G3dGlb, s32 *, 0xFC) & ~0x50);
    MTX_Copy44To43_(View3D_GetViewMtx(renderer), &data_027e1e58);
    M2C_FIELD(&NNS_G3dGlb, s32 *, 0xFC) = (s32) (M2C_FIELD(&NNS_G3dGlb, s32 *, 0xFC) & ~0xE8);
    renderer->polygonId                 = 0;
    renderer->stateFlags                = (u16) (renderer->stateFlags | 4);
    return (u32) ((u8 *) renderer + 0x700);
}
