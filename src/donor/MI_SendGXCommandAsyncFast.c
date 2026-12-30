/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* MI_SendGXCommandAsyncFast from projets/rayman-rr/src/donor/MI_SendGXCommandAsyncFast.c (same code in another game of this
 * workspace), reused by tools/donor_match.py */
typedef unsigned int u32;
typedef int s32;
typedef s32 BOOL;
extern void MI_WaitDma(u32 dmaNo);
typedef void (*UnkDmaCallback)(void *arg);
typedef void (*UnkIrqHandler)(void);
typedef struct {
    volatile BOOL isBusy;
    u32 dmaNo;
    u32 src;
    u32 size;
    UnkDmaCallback callback;
    void *arg;
    u32 fifoCond;
    UnkIrqHandler fifoIntrHandler;
} UnkGxCmdDmaState;
extern UnkGxCmdDmaState data_02146344;
extern void MIi_DmaSetParams(u32 dmaNo, const void *src, void *dest, u32 ctrl);
extern void OSi_EnterDmaCallback(u32 dmaNo, UnkDmaCallback callback, void *arg);
extern void MIi_CheckAnotherAutoDMA(u32 dmaNo, u32 dmaType);
extern void MIi_CheckDma0SourceAddress(u32 dmaNo, u32 src, u32 size, u32 dir);
extern void MIi_DMAFastCallback(void *arg);
static inline void UnkCallCallback(UnkDmaCallback callback, void *arg) {
    if (callback) {
        callback(arg);
    }
}

/* Library function: faster asynchronous sending of geometry commands to the 3D engine by DMA. */
void MI_SendGXCommandAsyncFast(u32 dmaNo, const void *src, u32 size, UnkDmaCallback callback, void *arg) {
    if (size == 0) {
        UnkCallCallback(callback, arg);
        return;
    }
    while (data_02146344.isBusy) {
    }
    data_02146344.isBusy   = 1;
    data_02146344.dmaNo    = dmaNo;
    data_02146344.callback = callback;
    data_02146344.arg      = arg;
    MIi_CheckAnotherAutoDMA(dmaNo, 0x38000000);
    MIi_CheckDma0SourceAddress(dmaNo, (u32) src, size, 0);
    MI_WaitDma(dmaNo);
    OSi_EnterDmaCallback(dmaNo, MIi_DMAFastCallback, 0);
    MIi_DmaSetParams(dmaNo, src, ((void *) REG_GXFIFO), 0xfc400000 | (size >> 2));
}
extern void MIi_DMAFastCallback(void *arg);
