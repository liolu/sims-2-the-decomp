/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Vec3 constructor that zeroes the three components and returns its address. */
void Vec3_CtorZero(s32 *vec) {
    volatile s32 t[6];
    t[0]   = 0;
    t[3]   = 0;
    vec[0] = 0;
    t[1]   = 0;
    t[4]   = 0;
    vec[1] = 0;
    t[2]   = 0;
    t[5]   = 0;
    vec[2] = 0;
}
