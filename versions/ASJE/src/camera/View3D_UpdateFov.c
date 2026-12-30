/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    s32 v;
} W1;

M2C_UNK Rect_GetHeight(u8 *);
M2C_UNK Fx_FromInt(s32 *, s32);
M2C_UNK Fx_Divide(s32 *, u8 *, W1);
M2C_UNK Fx_Tan(s32 *, W1);
M2C_UNK Fx_Assign(u8 *, W1);
M2C_UNK FX_Div(s32, s32);
M2C_UNK FX_Atan(s32);

/* Recomputes the horizontal field of view (+0x17C) from the vertical one (+0x178) and the viewport rectangle
 * (+0x184), if requested. */
void View3D_UpdateFov(View3D *view) {
    s32 scratch[12];
    s32 r;
    s32 t;

    if (((u32) (view->dirtyFlags << 31)) >> 31 == 0) {
        return;
    }
    r = Rect_GetHeight((u8 *) &view->viewportLeft);
    Fx_FromInt(&scratch[7], (r + 1) >> 1);
    Fx_FromInt(&scratch[11], 2);
    Fx_Divide(&scratch[10], (u8 *) view + 0x178, *(W1 *) &scratch[11]);
    Fx_Tan(&scratch[9], *(W1 *) &scratch[10]);
    Fx_Divide(&scratch[8], (u8 *) &scratch[7], *(W1 *) &scratch[9]);
    Fx_Assign((u8 *) &view->focalDistance, *(W1 *) &scratch[8]);
    scratch[2]       = 0x2000;
    scratch[5]       = 0x2000;
    scratch[4]       = view->focalDistance;
    t                = FX_Div(((view->viewportRight - view->viewportLeft) + 1 >> 1) << 12, scratch[4]);
    scratch[1]       = (s32) (((s64) t * scratch[5] + 0x800) >> 12);
    scratch[6]       = scratch[1];
    r                = FX_Atan(scratch[6]);
    scratch[0]       = r;
    scratch[3]       = r;
    view->fovX       = r;
    view->dirtyFlags = (u32) view->dirtyFlags & ~1;
    view->dirtyFlags = (u32) view->dirtyFlags | 4;
}
