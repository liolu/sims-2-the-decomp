/* compiler: 1.2/sp2p3  */
#include "m2c.h"
#include "nds_regs.h"

M2C_UNK OS_Terminate();

/* Library function: checks that the source address is allowed for DMA channel 0. */
void MIi_CheckDma0SourceAddress(s32 dmaNo, s32 source, s32 size, s32 direction) {
    s32 var_r1;
    u32 temp_r0;
    u32 temp_r0_2;

    var_r1 = source;
    if (dmaNo != 0) {
        return;
    }
    temp_r0 = var_r1 & 0xFF000000;
    switch (direction) {                                 /* irregular */
        case 0x800000:
            var_r1 -= size;
            break;
        case 0x0:
            var_r1 += size;
            break;
    }
    if ((temp_r0 != REG_DISPCNT) && (temp_r0 < 0x08000000U)) {
        temp_r0_2 = var_r1 & 0xFF000000;
        if ((temp_r0_2 != REG_DISPCNT) && (temp_r0_2 < 0x08000000U)) {
            return;
        }
    }
    OS_Terminate();
}
