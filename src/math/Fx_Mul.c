/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    s32 v;
} Fx;

/* Multiplies two 20.12 fixed point numbers (*left by right) with rounding and writes the result to result. */
void Fx_Mul(s32 *result, s32 *left, Fx right) {
    s64 product;
    product = (s64) *left * right.v;
    product = product + 0x800;
    *result = (s32) (product >> 12);
}
