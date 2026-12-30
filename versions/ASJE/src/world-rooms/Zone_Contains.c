/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Tests whether position position is inside zone zone in x and z (center +0, half sizes +0xC and +0x14); height is
 * ignored. */
s32 Zone_Contains(u8 *zone, u8 *position) {
    volatile s32 scratch[15];
    s32 lr, ip, r2, r3, r0, r1;

    lr          = ((Zone *) zone)->halfX;
    scratch[12] = lr;
    scratch[8]  = lr;
    ip          = *(s32 *) zone;
    r2          = ip - lr;
    scratch[0]  = r2;
    scratch[4]  = r2;
    r3          = *(s32 *) position;
    if (r3 >= r2) {
        r2         = ip + lr;
        scratch[9] = lr;
        scratch[1] = r2;
        scratch[5] = r2;
        if (r3 <= r2) {
            r3          = ((Zone *) zone)->halfZ;
            scratch[13] = r3;
            scratch[10] = r3;
            r2          = ((Zone *) zone)->centerZ;
            r0          = r2 - r3;
            scratch[2]  = r0;
            scratch[6]  = r0;
            r1          = *(s32 *) (position + 8);
            if (r1 >= r0) {
                r0          = r2 + r3;
                scratch[11] = r3;
                scratch[3]  = r0;
                scratch[7]  = r0;
                if (r1 <= r0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
