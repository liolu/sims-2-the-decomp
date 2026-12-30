/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK FX_DivAsync();
M2C_UNK FX_GetDivResult();

/* Library function (fixed point): divides two values with the hardware divider and returns the result. */
void FX_Div(void) {
    FX_DivAsync();
    FX_GetDivResult();
}
