/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_02063920 from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSDK/src/gx/gx.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned int u32;
extern u32 data_02138814;
extern void MI_WaitDma(u32 dmaNo);
extern u32 data_02138814;

/* Library function: chooses the DMA channel used by the graphics loads and returns the previous one. */
u32 GX_SetDefaultDMA(u32 dmaNo) {
    u32 prev = data_02138814;
    u32 e;
    if (prev != -1) {
        MI_WaitDma(prev);
    }
    e             = OS_DisableInterrupts();
    data_02138814 = dmaNo;
    OS_RestoreInterrupts(e);
    return prev;
}
