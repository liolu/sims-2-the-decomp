/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

extern u8 gCardCommon;
extern u8 data_02148720;
void MIi_CardDmaCopy32(s32, s32, s32, s32);
void CARDi_SetRomOp(u32, u32);

/* Library function: sets up the DMA for a game card ROM transfer. */
void CARDi_SetCardDma(void) {
    u8 *r4 = (u8 *) &gCardCommon;
    u32 v;

    MIi_CardDmaCopy32(*(s32 *) (r4 + 0x24), 0x04100010, *(s32 *) (r4 + 0x1C), 0x200);
    v = *(u32 *) (r4 + 0x18);
    CARDi_SetRomOp((v >> 8) | 0xB7000000, v << 0x18);
    *(volatile u32 *) REG_ROMCTRL = *(u32 *) (&data_02148720 + 4);
}
