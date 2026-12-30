#include "m2c.h"
#include "nds_regs.h"

/* Library function: sets the allocation of the shared work RAM. */
void MI_SetWramBank(s8 bank) {
    *(s8 *) REG_WRAMCNT = bank;
}
