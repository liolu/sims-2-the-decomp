#include "m2c.h"
#include "nds_regs.h"

/* Library function: gives the game card bus to this processor. */
void OSi_AllocateCardBus(void) {
    *(u16 *) REG_EXMEMCNT &= ~0x800;
}
