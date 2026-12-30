#include "m2c.h"
#include "nds_regs.h"

/* Library function: gives the cartridge bus back. */
void OSi_FreeCartridgeBus(void) {
    *(u16 *) REG_EXMEMCNT |= 0x80;
}
