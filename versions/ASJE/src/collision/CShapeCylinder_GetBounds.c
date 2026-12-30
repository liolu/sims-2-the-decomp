/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Computes the min and max limits in x, y, z of the cylinder from its radius (+0x1C) and half height (+0x18). */
void CShapeCylinder_GetBounds(volatile s32 *self, s32 *bounds) {
    volatile s32 tmp[10];
    s32 t;

    t         = -self[7];
    tmp[0]    = t;
    tmp[3]    = t;
    bounds[0] = t;
    t         = self[7];
    tmp[4]    = t;
    bounds[1] = t;
    t         = -self[6];
    tmp[1]    = t;
    tmp[5]    = t;
    bounds[2] = t;
    t         = self[6];
    tmp[6]    = t;
    bounds[3] = t;
    t         = -self[7];
    tmp[2]    = t;
    tmp[7]    = t;
    bounds[4] = t;
    t         = self[7];
    tmp[8]    = t;
    bounds[5] = t;
}
