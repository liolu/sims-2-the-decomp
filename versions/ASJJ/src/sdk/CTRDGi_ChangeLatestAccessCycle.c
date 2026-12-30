#include "m2c.h"
#include "nds_regs.h"

/* Library function: sets the slowest GBA cartridge access timing. */
void CTRDGi_ChangeLatestAccessCycle(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = (s32) ((s32) (*(u16 *) REG_EXMEMCNT & 0xC) >> 2);
    M2C_FIELD(arg0, s32 *, 4) = (s32) ((s32) (*(u16 *) REG_EXMEMCNT & 0x10) >> 4);
    *(u16 *) REG_EXMEMCNT     = (*(u16 *) REG_EXMEMCNT & ~0xC) | 0xC;
    *(u16 *) REG_EXMEMCNT &= ~0x10;
}
