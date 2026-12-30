/* compiler: 1.2/sp2p3 */
#include "nds_regs.h"
/* FX_GetSqrtResult from projets/rayman-rr/src/nitro/fx/fx_cp_2.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long fx32;
typedef unsigned short u16;
typedef unsigned long u32;

/* Library function (fixed point): waits for the square root unit and returns the rounded result. */
fx32 FX_GetSqrtResult(void) {
    while (*(volatile u16 *) REG_SQRTCNT & 0x8000) {
    }
    return (*(volatile u32 *) REG_SQRT_RESULT + 0x200) >> 10;
}
