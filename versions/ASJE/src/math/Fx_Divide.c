/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    s32 v;
} Fx;
s32 FX_Div(s32 a, s32 b);

/* Divides the Fx32 number pointed to by numerator by divisor with the hardware divider and stores the quotient in
 * result. */
void Fx_Divide(s32 *result, s32 *numerator, Fx divisor) {
    *result = FX_Div(*numerator, divisor.v);
}
