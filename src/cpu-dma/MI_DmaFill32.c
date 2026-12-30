/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* func_020670cc from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSDK/src/mi/mi_dma.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned int u32;
typedef volatile u32 vu32;
extern void MI_DmaFill32(u32 dmaNo, void *dest, u32 data, u32 size);
extern void MIi_DmaSetParams_wait_noInt(u32 dmaNo, volatile const void *src, void *dest, u32 ctrl);

/* Library function: DMA fill in 32-bit units. */
void MI_DmaFill32(u32 dmaNo, void *dest, u32 data, u32 size) {
    vu32 *cnt;
    if (size == 0) {
        return;
    }
    cnt = &(((vu32 *) REG_DMA0SAD)[(dmaNo) * 3 + 2]);
    while (*cnt & 0x80000000) {
    }
    {
        u32 e                              = OS_DisableInterrupts();
        (((vu32 *) REG_DMA0FILL)[(dmaNo)]) = data;
        MIi_DmaSetParams_wait_noInt(dmaNo, &(((vu32 *) REG_DMA0FILL)[(dmaNo)]), dest, 0x85000000 | (size >> 2));
        OS_RestoreInterrupts(e);
    }
    while (*cnt & 0x80000000) {
    }
}
