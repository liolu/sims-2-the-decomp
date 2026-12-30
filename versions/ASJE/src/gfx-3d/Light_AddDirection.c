/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void Vec3_Length(s32 *, s32 *);
extern void Vec3_Normalize(s32 *);

/* If arg2 is within the radius (+0x18) of light light, adds to vector sum the unit direction from the light to
 * that point. */
void Light_AddDirection(void *light, s32 unused, void *arg2, void *sum) {
    volatile s32 frame[11];
    s32 z0;
    s32 y0;
    s32 x0;
    s32 d0;
    s32 d1;
    s32 d2;
    s32 radius;
    s32 dist;
    s32 t;

    z0        = ((s32 *) light)[2];
    frame[5]  = z0;
    d2        = ((s32 *) arg2)[2] - z0;
    y0        = ((s32 *) light)[1];
    frame[6]  = y0;
    d1        = ((s32 *) arg2)[1] - y0;
    x0        = ((s32 *) light)[0];
    frame[7]  = x0;
    d0        = ((s32 *) arg2)[0] - x0;
    frame[8]  = d0;
    frame[9]  = d1;
    frame[10] = d2;
    Vec3_Length((s32 *) &frame[0], (s32 *) &frame[8]);
    radius   = ((s32 *) light)[6];
    dist     = frame[0];
    frame[1] = radius;
    if (dist >= radius) {
        return;
    }
    Vec3_Normalize((s32 *) &frame[8]);
    t        = frame[8];
    frame[2] = t;
    ((s32 *) sum)[0] += t;
    t        = frame[9];
    frame[3] = t;
    ((s32 *) sum)[1] += t;
    t        = frame[10];
    frame[4] = t;
    ((s32 *) sum)[2] += t;
}
