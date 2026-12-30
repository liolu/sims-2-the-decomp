/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad0[4];
    s32 x;
    s32 y;
    s32 z;
    u8 pad10[3];
    s8 type;
} Shape;

void Vec3_GetNormalized(s32 *out, volatile s32 *v, s32 c, s32 d);
void CShape_PushSphereCube(s32 *out, Shape *a, Shape *b);
void CShape_PushSphereCylinder(s32 *out, Shape *a, Shape *b);
void CShape_PushCubeCylinder(s32 *out, Shape *a, Shape *b);
void CShape_PushCylinderCylinder(s32 *out, Shape *a, Shape *b);

/* Computes the unit direction that separates two touching shapes, picking the routine from the pair of types
 * (+0x13). */
void CShape_CalcPushDirection(s32 *out, Shape *shapeA, Shape *shapeB) {
    volatile s32 st[6];
    s32 ax;
    s32 ay;
    s32 az;
    s32 dx;
    s32 dy;
    s32 dz;

    switch (shapeA->type * 6 + shapeB->type) {
        case 0:
            az    = shapeA->z;
            st[2] = az;
            dz    = shapeB->z - az;
            ay    = shapeA->y;
            st[1] = ay;
            dy    = shapeB->y - ay;
            ax    = shapeA->x;
            st[0] = ax;
            dx    = shapeB->x - ax;
            st[3] = dx;
            st[4] = dy;
            st[5] = dz;
            Vec3_GetNormalized(out, &st[3], dx, ax);
            return;
        case 5:
            CShape_PushSphereCube(out, shapeA, shapeB);
            return;
        case 3:
            CShape_PushSphereCylinder(out, shapeA, shapeB);
            return;
        case 30:
            CShape_PushSphereCube(out, shapeB, shapeA);
            return;
        case 35:
            out[0] = 0;
            out[1] = 0;
            out[2] = 0;
            return;
        case 33:
            CShape_PushCubeCylinder(out, shapeA, shapeB);
            return;
        case 18:
            CShape_PushSphereCylinder(out, shapeB, shapeA);
            return;
        case 23:
            CShape_PushCubeCylinder(out, shapeB, shapeA);
            return;
        case 21:
            CShape_PushCylinderCylinder(out, shapeA, shapeB);
            return;
        case 4:
        case 22:
        case 24:
        case 27:
        case 28:
        case 29:
        case 34:
            out[0] = 0;
            out[1] = 0;
            out[2] = 0;
            return;
        default:
            out[0] = 0;
            out[1] = 0;
            out[2] = 0;
            return;
    }
}
