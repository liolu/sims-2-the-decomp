/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"
extern "C" void GX_DisableBankForLCDC();
extern "C" void GX_SetBankForLCDC(s32);
extern "C" void MIi_CpuClearFast(s32, s32, s32);

/* At startup, zeroes all VRAM and palettes and hides all sprites. */
extern "C" void Vram_ClearAll(void) {
    volatile s32 tmp[5];
    s32 fillValue;
    GX_SetBankForLCDC(0x1FF);
    tmp[2]    = 0;
    fillValue = tmp[2];
    MIi_CpuClearFast(fillValue, HW_LCDC_VRAM, 0xA4000);
    GX_DisableBankForLCDC();
    tmp[0]    = 0xC0;
    fillValue = tmp[0];
    MIi_CpuClearFast(fillValue, HW_OAM, 0x400);
    tmp[1]    = 0xC0;
    fillValue = tmp[1];
    MIi_CpuClearFast(fillValue, HW_OAM_SUB, 0x400);
    tmp[3]    = 0;
    fillValue = tmp[3];
    MIi_CpuClearFast(fillValue, HW_BG_PLTT, 0x400);
    tmp[4]    = 0;
    fillValue = tmp[4];
    MIi_CpuClearFast(fillValue, HW_BG_PLTT_SUB, 0x400);
}
