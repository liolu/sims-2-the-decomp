/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    s32 v;
} Fx;

/* Multiplies in place the Fx32 number pointed to by number by factor, with rounding. */
void Fx_MulAssign(s32 *number, Fx factor) {
    volatile s32 scratch[2];
    s64 product;
    s32 result;
    product    = (s64) *number * factor.v;
    product    = product + 0x800;
    result     = (s32) (product >> 12);
    scratch[0] = result;
    scratch[1] = result;
    *number    = result;
}
