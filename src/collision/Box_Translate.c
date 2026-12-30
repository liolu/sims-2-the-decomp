/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Moves an axis-aligned box: box = box (xmin, xmax, ymin, ymax, zmin, zmax), vector = vector added, outBox =
 * output box. */
void Box_Translate(s32 *box, s32 *vector, s32 *outBox) {
    volatile s32 st[18];
    s32 a;
    s32 s;
    a         = vector[0];
    st[12]    = a;
    s         = box[0] + a;
    st[0]     = s;
    st[6]     = s;
    outBox[0] = s;
    a         = vector[0];
    st[13]    = a;
    s         = box[1] + a;
    st[1]     = s;
    st[7]     = s;
    outBox[1] = s;
    a         = vector[1];
    st[14]    = a;
    s         = box[2] + a;
    st[2]     = s;
    st[8]     = s;
    outBox[2] = s;
    a         = vector[1];
    st[15]    = a;
    s         = box[3] + a;
    st[3]     = s;
    st[9]     = s;
    outBox[3] = s;
    a         = vector[2];
    st[16]    = a;
    s         = box[4] + a;
    st[4]     = s;
    st[10]    = s;
    outBox[4] = s;
    a         = vector[2];
    st[17]    = a;
    s         = box[5] + a;
    st[5]     = s;
    st[11]    = s;
    outBox[5] = s;
}
