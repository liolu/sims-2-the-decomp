/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK Mtx_TransformPoint44(s32 *, void *, void *);
M2C_UNK Mtx_SetRotation(void *, void *);
M2C_UNK MTX_Identity44_(void *);
M2C_UNK MTX_ScaleApply44(void *, void *, s32, s32, s32);

/* Repositions the collision sphere from the actor matrix and its local offset. */
void CShapeSphere_UpdateTransform(CShapeSphere *self, void *arg1, void *localShape, void *xform) {
    volatile s32 w[4];
    s32 out[3];
    void *temp_r0;
    void *temp_r3;
    s32 v;

    if (*(u8 *) ((u8 *) xform + 0x64) == 1) {
        *(u8 *) ((u8 *) xform + 0x64) = 0U;
        MTX_Identity44_((u8 *) xform + 0x24);
        temp_r3 = (u8 *) xform + 0x18;
        temp_r0 = (u8 *) xform + 0x24;
        MTX_ScaleApply44(temp_r0, temp_r0, *(s32 *) ((u8 *) xform + 0x18), *(s32 *) ((u8 *) temp_r3 + 4),
                         *(s32 *) ((u8 *) temp_r3 + 8));
        Mtx_SetRotation((u8 *) xform + 0x24, (u8 *) xform + 0xC);
        *(s32 *) ((u8 *) xform + 0x54) = *(s32 *) ((u8 *) xform + 0);
        *(s32 *) ((u8 *) xform + 0x58) = *(s32 *) ((u8 *) xform + 4);
        *(s32 *) ((u8 *) xform + 0x5C) = *(s32 *) ((u8 *) xform + 8);
    }
    Mtx_TransformPoint44(out, (u8 *) xform + 0x24, (u8 *) localShape + 4);
    v             = out[0];
    w[1]          = v;
    self->centerX = v;
    v             = out[1];
    w[2]          = v;
    self->centerY = v;
    v             = out[2];
    w[3]          = v;
    self->centerZ = v;
    v             = *(s32 *) ((u8 *) localShape + 0x18);
    w[0]          = v;
    self->radius  = v;
}
