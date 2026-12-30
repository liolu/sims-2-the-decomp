/* compiler: 1.2/sp2p3 */
#include "nds_regs.h"
/* func_020c6fb0 from projets/eyeshield-21/src/auto/func_020c6fb0.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long s32;
typedef unsigned long u32;
extern void CARDi_SetRomOp(u32, u32);

/* Sends command 0xB8 to the game card, waits for the data and returns the chip id read at port 0x04100010. */
u32 CARDi_ReadRomIDCore(void) {
    u32 v;

    CARDi_SetRomOp(0xB8000000, 0);
    v                             = *(s32 *) 0x027FFE60;
    v                             = (v & ~HW_OAM) | 0xA7000000;
    *(volatile s32 *) REG_ROMCTRL = v & ~0x1FFF;
    while (!(*(volatile s32 *) REG_ROMCTRL & 0x800000)) {
    }
    return *(s32 *) 0x04100010;
}
