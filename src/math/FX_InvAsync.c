/* compiler: 1.2/sp2p3 */
#include "nds_regs.h"
/* FX_InvAsync from projets/rayman-rr/src/nitro/fx/fx_cp_4.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long fx32;
typedef unsigned short u16;
typedef unsigned long u32;
typedef unsigned long long u64;

/* Library function (fixed point): starts the computation of 1 / x on the hardware divider. */
void FX_InvAsync(fx32 x) {
    *(volatile u16 *) REG_DIVCNT    = 1;
    *(volatile u64 *) REG_DIV_NUMER = (u64) 0x1000 << 32;
    *(volatile u64 *) REG_DIV_DENOM = (u32) x;
}
