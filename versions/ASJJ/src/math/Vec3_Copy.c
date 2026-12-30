/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Copies the three Fx32 components of the vector vector into dest. */
void Vec3_Copy(void *dest, void *vector) {
    volatile s32 sp[4];
    s32 v;

    v                          = *(s32 *) vector;
    sp[0]                      = v;
    *(s32 *) dest              = v;
    v                          = *(s32 *) ((u8 *) vector + 4);
    sp[1]                      = v;
    *(s32 *) ((u8 *) dest + 4) = v;
    v                          = *(s32 *) ((u8 *) vector + 8);
    sp[2]                      = v;
    *(s32 *) ((u8 *) dest + 8) = v;
}
