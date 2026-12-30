/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* func_02067540 from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSDK/src/mi/mi_dma_gxcommand.c (license: none),
 * reused by tools/donor_match.py */
typedef unsigned int u32;
typedef int s32;
typedef volatile u32 vu32;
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
extern UnkGxCmdDmaState data_02146204;
extern void OS_SetIrqFunction(u32 mask, UnkIrqHandler handler);
extern UnkIrqHandler OS_GetIrqFunction(u32 mask);
extern void OS_EnableIrqMask(u32 mask);
extern void MIi_CheckDma0SourceAddress(u32 dmaNo, u32 src, u32 size, u32 dir);
extern void MIi_FIFOCallback(void);
static inline void UnkCallCallback(UnkDmaCallback callback, void *arg) {
    if (callback) {
        callback(arg);
    }
}

/* Library function: sends geometry commands to the 3D engine by DMA, asynchronously. */
void MI_SendGXCommandAsync(u32 dmaNo, const void *src, u32 size, UnkDmaCallback callback, void *arg) {
    u32 e;

    if (size == 0) {
        UnkCallCallback(callback, arg);
        return;
    }
    while (data_02146204.isBusy) {
    }
    while (!((((*(vu32 *) REG_GXSTAT) & 0x7000000) >> 24) & 2)) {
    }
    data_02146204.isBusy   = 1;
    data_02146204.dmaNo    = dmaNo;
    data_02146204.src      = (u32) src;
    data_02146204.size     = size;
    data_02146204.callback = callback;
    data_02146204.arg      = arg;
    MIi_CheckDma0SourceAddress(dmaNo, (u32) src, size, 0);
    MI_WaitDma(dmaNo);

    e                             = OS_DisableInterrupts();
    data_02146204.fifoCond        = ((*(vu32 *) REG_GXSTAT) & 0xc0000000) >> 30;
    data_02146204.fifoIntrHandler = OS_GetIrqFunction(0x200000);
    (*(vu32 *) REG_GXSTAT)        = ((*(vu32 *) REG_GXSTAT) & ~0xc0000000) | 0x40000000;
    OS_SetIrqFunction(0x200000, MIi_FIFOCallback);
    OS_EnableIrqMask(0x200000);
    MIi_FIFOCallback();
    OS_RestoreInterrupts(e);
}
void MIi_FIFOCallback(void);
