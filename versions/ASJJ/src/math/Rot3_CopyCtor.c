/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Copy constructor of a rotation of three Fx32 angles: copies src into dest; used for the rotation field of
 * transforms. */
void Rot3_CopyCtor(void *dest, void *src) {
    volatile s32 sp[4];
    s32 v;

    v                          = *(s32 *) src;
    sp[0]                      = v;
    *(s32 *) dest              = v;
    v                          = *(s32 *) ((u8 *) src + 4);
    sp[1]                      = v;
    *(s32 *) ((u8 *) dest + 4) = v;
    v                          = *(s32 *) ((u8 *) src + 8);
    sp[2]                      = v;
    *(s32 *) ((u8 *) dest + 8) = v;
}
