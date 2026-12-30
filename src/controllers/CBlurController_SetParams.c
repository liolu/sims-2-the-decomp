/* compiler: 1.2/sp2p3 */
#include "m2c.h"
void ControllerParams_Copy(void *);

/* Copies the blur parameters: target actor (+0x10), x, y, z offset (+0x14 to +0x1C) and distance toward the camera
 * (+0x20). */
void CBlurController_SetParams(u8 *self, u8 *params) {
    volatile s32 tmp[4];
    s32 *source;
    s32 *dest;

    source = (s32 *) params;
    dest   = (s32 *) self;
    ControllerParams_Copy(self + 24);
    dest[10] = source[4];
    tmp[1]   = source[5];
    dest[11] = source[5];
    tmp[2]   = source[6];
    dest[12] = source[6];
    tmp[3]   = source[7];
    dest[13] = source[7];
    tmp[0]   = source[8];
    dest[14] = source[8];
}
