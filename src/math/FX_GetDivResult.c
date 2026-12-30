/* compiler: 1.2/sp2p3 */
#include "nds_regs.h"
/* FX_GetDivResult from projets/rayman-rr/src/nitro/fx/fx_cp_5.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long fx32;
typedef unsigned short u16;
typedef unsigned long long u64;

/* Library function (fixed point): waits for the divider and returns the rounded result. */
fx32 FX_GetDivResult(void) {
    while (*(volatile u16 *) REG_DIVCNT & 0x8000) {
    }
    return (*(volatile u64 *) REG_DIV_RESULT + 0x80000) >> 20;
}
