/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef volatile u32 vu32;
typedef volatile u16 vu16;

/* Library function: stops the DMA channel dmaNo. */
void MI_StopDma(u32 dmaNo) {
    u32 e = OS_DisableInterrupts();
    (((vu16 *) REG_DMA0SAD)[(dmaNo) * 6 + 5]) &= ~0x3a00;
    (((vu16 *) REG_DMA0SAD)[(dmaNo) * 6 + 5]) &= ~0x8000;
    (((vu16 *) REG_DMA0SAD)[(dmaNo) * 6 + 5]);
    (((vu16 *) REG_DMA0SAD)[(dmaNo) * 6 + 5]);
    if (dmaNo == 0) {
        vu32 *p = (vu32 *) (REG_DMA0SAD + dmaNo * 12);
        p[0]    = 0;
        p[1]    = 0;
        p[2]    = 0x81400001;
    }
    OS_RestoreInterrupts(e);
}
