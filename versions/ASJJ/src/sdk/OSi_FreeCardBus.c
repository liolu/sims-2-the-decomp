#include "m2c.h"
#include "nds_regs.h"

/* Library function: gives the game card bus back. */
void OSi_FreeCardBus(void) {
    *(u16 *) REG_EXMEMCNT |= 0x800;
}
