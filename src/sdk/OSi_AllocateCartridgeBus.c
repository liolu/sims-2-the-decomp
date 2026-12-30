#include "m2c.h"
#include "nds_regs.h"

/* Library function: gives the cartridge bus to this processor. */
void OSi_AllocateCartridgeBus(void) {
    *(u16 *) REG_EXMEMCNT &= ~0x80;
}
