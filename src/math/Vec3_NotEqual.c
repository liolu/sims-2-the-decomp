/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Returns 1 if the Vec3 left and right differ in at least one component, else 0. */
s32 Vec3_NotEqual(s32 *left, s32 *right) {
    volatile s32 scratch[4];
    s32 t;
    if ((t = right[0], scratch[0] = t, left[0] != t) || (t = right[1], scratch[1] = t, left[1] != t) ||
        (t = right[2], scratch[2] = t, left[2] != t)) {
        return 1;
    }
    return 0;
}
