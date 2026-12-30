/* compiler: 1.2/sp2p3  */
#include "m2c.h"
#include "nds_regs.h"

/* Library function: returns whether the LCD screens are powered. */
s32 PM_GetLCDPower(void) {
    if (*(u16 *) REG_POWCNT1 & 1) {
        return 1;
    }
    return 0;
}
