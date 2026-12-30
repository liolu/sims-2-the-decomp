/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK Mtx_TransformPoint44(s32 *, void *, void *);
M2C_UNK Mtx_SetRotation(void *, void *);
M2C_UNK MTX_Identity44_(void *);
M2C_UNK MTX_ScaleApply44(void *, void *, s32, s32, s32);

/* Repositions the collision cylinder from the actor matrix and its local offset. */
void CShapeCylinder_UpdateTransform(CShapeCylinder *self, s32 dummy, u8 *localShape, u8 *xform) {
    volatile s32 tmp[8];
    s32 v;
    u8 *p;

    if (M2C_FIELD(xform, u8 *, 0x64) == 1) {
        M2C_FIELD(xform, u8 *, 0x64) = (u8) 0;
        MTX_Identity44_(xform + 0x24);
        p = xform + 0x18;
        v = M2C_FIELD(p, s32 *, 8);
        MTX_ScaleApply44(xform + 0x24, xform + 0x24, M2C_FIELD(xform, s32 *, 0x18), M2C_FIELD(p, s32 *, 4), v);
        Mtx_SetRotation(xform + 0x24, xform + 0xC);
        M2C_FIELD(xform, s32 *, 0x54) = (s32) M2C_FIELD(xform, s32 *, 0);
        M2C_FIELD(xform, s32 *, 0x58) = (s32) M2C_FIELD(xform, s32 *, 4);
        M2C_FIELD(xform, s32 *, 0x5C) = (s32) M2C_FIELD(xform, s32 *, 8);
    }
    Mtx_TransformPoint44((s32 *) &tmp[5], xform + 0x24, localShape + 4);
    v                = tmp[5];
    tmp[2]           = v;
    self->centerX    = v;
    v                = tmp[6];
    tmp[3]           = v;
    self->centerY    = v;
    v                = tmp[7];
    tmp[4]           = v;
    self->centerZ    = v;
    v                = M2C_FIELD(localShape, s32 *, 0x18);
    tmp[0]           = v;
    self->radius     = v;
    v                = M2C_FIELD(localShape, s32 *, 0x1C);
    tmp[1]           = v;
    self->halfHeight = v;
}
