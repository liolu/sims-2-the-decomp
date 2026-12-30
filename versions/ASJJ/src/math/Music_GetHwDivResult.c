/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

/* Waits for the DS hardware divider to finish (register 0x04000280) and returns the 32-bit quotient read at
 * 0x040002A0; tempo computation helper. */
s32 Music_GetHwDivResult(void) {
    volatile u16 *divControl = (volatile u16 *) REG_DIVCNT;
    while (*divControl & 0x8000) {
    }
    return *(s32 *) REG_DIV_RESULT;
}
