/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK FX_InvAsync();
M2C_UNK FX_GetDivResult();

/* Library function (fixed point): computes the inverse of a value with the hardware divider. */
void FX_Inv(void) {
    FX_InvAsync();
    FX_GetDivResult();
}
