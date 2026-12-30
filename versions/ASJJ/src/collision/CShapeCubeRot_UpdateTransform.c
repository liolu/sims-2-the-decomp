/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 x, y, z;
} V3;

void MTX_Identity44_(void *, s32);
void MTX_ScaleApply44(void *, void *, s32, s32, s32);
void Mtx_SetRotation(void *, void *);
void Mtx_TransformPoint44(volatile s32 *, void *, void *);

/* Repositions the oriented cube from the actor matrix, combining its own rotation (+0x24) with the actor's. */
void CShapeCubeRot_UpdateTransform(s32 *out, s32 unused, s32 *local, u8 *xform) {
    volatile s32 fr[23];
    V3 *q;
    s32 *p;
    s32 t;
    s32 a;
    s32 b;
    s32 c;
    s32 sx;
    s32 sy;
    s32 sz;

    if (xform[0x64] == 1) {
        xform[0x64] = 0;
        MTX_Identity44_(xform + 0x24, 0);
        q = (V3 *) (xform + 0x18);
        MTX_ScaleApply44(xform + 0x24, xform + 0x24, q->x, q->y, q->z);
        Mtx_SetRotation(xform + 0x24, xform + 0xc);
        *(s32 *) (xform + 0x54) = *(s32 *) (xform + 0x0);
        *(s32 *) (xform + 0x58) = *(s32 *) (xform + 0x4);
        *(s32 *) (xform + 0x5c) = *(s32 *) (xform + 0x8);
    }
    Mtx_TransformPoint44(&fr[20], xform + 0x24, local + 1);
    t       = fr[20];
    fr[6]   = t;
    out[1]  = t;
    t       = fr[21];
    fr[7]   = t;
    out[2]  = t;
    t       = fr[22];
    fr[8]   = t;
    out[3]  = t;
    t       = local[6];
    fr[0]   = t;
    out[6]  = t;
    t       = local[7];
    fr[1]   = t;
    out[7]  = t;
    t       = local[8];
    fr[2]   = t;
    out[8]  = t;
    p       = (s32 *) (xform + 0xc);
    a       = p[2];
    fr[11]  = a;
    sz      = local[11] + a;
    fr[5]   = sz;
    b       = p[1];
    fr[12]  = b;
    sy      = local[10] + b;
    fr[4]   = sy;
    c       = *(s32 *) (xform + 0xc);
    fr[13]  = c;
    sx      = local[9] + c;
    fr[3]   = sx;
    fr[14]  = sx;
    fr[17]  = sx;
    fr[15]  = sy;
    fr[18]  = sy;
    fr[16]  = sz;
    fr[19]  = sz;
    out[9]  = sx;
    t       = fr[18];
    fr[9]   = t;
    out[10] = t;
    t       = fr[19];
    fr[10]  = t;
    out[11] = t;
}
