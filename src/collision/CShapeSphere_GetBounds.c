/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Computes the min and max limits in x, y, z of the sphere from its radius (+0x18). */
void CShapeSphere_GetBounds(s32 *self, s32 *bounds) {
    volatile s32 tmp[10];
    tmp[0]    = -self[6];
    tmp[3]    = -self[6];
    bounds[0] = -self[6];
    tmp[4]    = self[6];
    bounds[1] = self[6];
    tmp[1]    = -self[6];
    tmp[5]    = -self[6];
    bounds[2] = -self[6];
    tmp[6]    = self[6];
    bounds[3] = self[6];
    tmp[2]    = -self[6];
    tmp[7]    = -self[6];
    bounds[4] = -self[6];
    tmp[8]    = self[6];
    bounds[5] = self[6];
}
