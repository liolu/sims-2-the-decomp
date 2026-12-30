/* compiler: 1.2/sp2p3 */
#include "nds_regs.h"
/* FX_DivAsync from projets/rayman-rr/src/nitro/fx/fx_cp.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long fx32;
typedef unsigned short u16;
typedef unsigned long u32;
typedef unsigned long long u64;

/* Library function (fixed point): starts the division num / den on the hardware divider. */
void FX_DivAsync(fx32 num, fx32 den) {
    *(volatile u16 *) REG_DIVCNT    = 1;
    *(volatile u64 *) REG_DIV_NUMER = (u64) (u32) num << 32;
    *(volatile u64 *) REG_DIV_DENOM = (u32) den;
}
