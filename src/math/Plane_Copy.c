/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Copies value four word plane (normal x, y, z and distance) from src to dest. */
void Plane_Copy(s32 *dest, s32 *src) {
    volatile s32 scratch[4];
    s32 value;
    value      = src[0];
    scratch[1] = value;
    dest[0]    = value;
    value      = src[1];
    scratch[2] = value;
    dest[1]    = value;
    value      = src[2];
    scratch[3] = value;
    dest[2]    = value;
    value      = src[3];
    scratch[0] = value;
    dest[3]    = value;
}
