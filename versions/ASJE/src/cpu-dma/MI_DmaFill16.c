/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* func_020fc56c from projets/sims-2-the/src/donor/func_020fc56c.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned short u16;
typedef unsigned long u32;
typedef volatile u32 vu32;
extern void MI_DmaFill16(u32 dmaNo, void *dest, u16 data, u32 size);
typedef u32 OSIntrMode;
extern OSIntrMode OS_DisableInterrupts(void);
extern OSIntrMode OS_RestoreInterrupts(OSIntrMode state);
extern void MIi_DmaSetParams_wait_noInt(u32 dmaNo, u32 src, u32 dest, u32 ctrl);

/* Library function: DMA fill in 16-bit units. */
void MI_DmaFill16(u32 dmaNo, void *dest, u16 data, u32 size) {
    vu32 *dmaCntp;
    if (size == 0) {
        return;
    }
    dmaCntp = &((vu32 *) REG_DMA0SAD)[dmaNo * 3 + 2];
    while (*(dmaCntp) & 0x80000000) {
    };
    {
        OSIntrMode enabled = OS_DisableInterrupts();
        vu32 *p            = (vu32 *) (REG_DMA0FILL + dmaNo * 4);
        *p                 = data;
        MIi_DmaSetParams_wait_noInt(dmaNo, (u32) p, (u32) dest, (0x81000000 | ((size) >> 1)));
        OS_RestoreInterrupts(enabled);
    }
    while (*(dmaCntp) & 0x80000000) {
    };
}
extern void MIi_DmaSetParams_wait_noInt(u32 dmaNo, u32 src, u32 dest, u32 ctrl);
