/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Copies a two component vector (X then Y) from src to dest; used to place sprites. */
void Vec2_Copy(s32 *dest, s32 *src) {
    volatile s32 scratch[2];
    s32 a;
    s32 b;
    a          = src[0];
    scratch[0] = a;
    dest[0]    = a;
    b          = src[1];
    scratch[1] = b;
    dest[1]    = b;
}
