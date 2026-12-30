/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Builds an axis-aligned box in box from center center and half sizes halfSize, in the order xmin, xmax, ymin,
 * ymax, zmin, zmax. */
void Box_FromCenter(s32 *box, s32 *center, s32 *halfSize) {
    volatile s32 st[18];
    s32 a;
    s32 s;
    a      = halfSize[0];
    st[12] = a;
    s      = center[0] - a;
    st[0]  = s;
    st[6]  = s;
    box[0] = s;
    a      = halfSize[0];
    st[13] = a;
    s      = center[0] + a;
    st[1]  = s;
    st[7]  = s;
    box[1] = s;
    a      = halfSize[1];
    st[14] = a;
    s      = center[1] - a;
    st[2]  = s;
    st[8]  = s;
    box[2] = s;
    a      = halfSize[1];
    st[15] = a;
    s      = center[1] + a;
    st[3]  = s;
    st[9]  = s;
    box[3] = s;
    a      = halfSize[2];
    st[16] = a;
    s      = center[2] - a;
    st[4]  = s;
    st[10] = s;
    box[4] = s;
    a      = halfSize[2];
    st[17] = a;
    s      = center[2] + a;
    st[5]  = s;
    st[11] = s;
    box[5] = s;
}
