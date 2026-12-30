/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

/* Starts a 32 by 32 bit division on the hardware divider (numerator = numerator, denominator = denominator); the
 * result is read separately. */
void Music_StartHwDiv(u32 numerator, u32 denominator) {
    volatile u32 *denomReg;
    *(volatile u16 *) REG_DIVCNT    = 0;
    *(volatile u32 *) REG_DIV_NUMER = numerator;
    denomReg                        = (volatile u32 *) REG_DIV_DENOM;
    *denomReg                       = denominator;
    denomReg[1]                     = 0;
}
