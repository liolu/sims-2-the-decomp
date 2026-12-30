/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* MI_DmaFill32Async from projets/rayman-rr/src/donor/MI_DmaFill32Async.c (same code in another game of this workspace), reused
 * by tools/donor_match.py */
typedef unsigned int u32;
typedef volatile u32 vu32;
extern void MI_WaitDma(u32 dmaNo);
typedef void (*UnkDmaCallback)(void *arg);
extern void MIi_DmaSetParams_noInt(u32 dmaNo, volatile const void *src, void *dest, u32 ctrl);
extern void OSi_EnterDmaCallback(u32 dmaNo, UnkDmaCallback callback, void *arg);
static inline void UnkCallCallback(UnkDmaCallback callback, void *arg) {
    if (callback) {
        callback(arg);
    }
}
static inline void UnkDmaFillAsync(u32 dmaNo, void *dest, u32 data, u32 ctrl) {
    u32 e                            = OS_DisableInterrupts();
    (((vu32 *) 0x040000e0)[(dmaNo)]) = data;
    MIi_DmaSetParams_noInt(dmaNo, &(((vu32 *) 0x040000e0)[(dmaNo)]), dest, ctrl);
    OS_RestoreInterrupts(e);
}

/* Library function: asynchronous 32-bit DMA fill with a completion callback. */
void MI_DmaFill32Async(u32 dmaNo, void *dest, u32 data, u32 size, UnkDmaCallback callback, void *arg) {
    if (size == 0) {
        UnkCallCallback(callback, arg);
        return;
    }
    MI_WaitDma(dmaNo);
    if (callback) {
        OSi_EnterDmaCallback(dmaNo, callback, arg);
        {
            u32 e      = OS_DisableInterrupts();
            u32 ctrl   = 0xc5000000 | (size >> 2);
            vu32 *fill = &(((vu32 *) REG_DMA0FILL)[(dmaNo)]);
            *fill      = data;
            MIi_DmaSetParams_noInt(dmaNo, fill, dest, ctrl);
            OS_RestoreInterrupts(e);
        }
    } else {
        UnkDmaFillAsync(dmaNo, dest, data, 0x85000000 | (size >> 2));
    }
}
extern void MI_WaitDma(u32 dmaNo);
