/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK MIi_DmaSetParams(M2C_UNK, M2C_UNK, M2C_UNK, s32);
M2C_UNK OSi_EnterDmaCallback(M2C_UNK, M2C_UNK (*)(s32), s32);
M2C_UNK MIi_CheckDma0SourceAddress(M2C_UNK, M2C_UNK, u32, M2C_UNK);
M2C_UNK MI_WaitDma(M2C_UNK);

/* Library function: asynchronous 32-bit DMA copy with a completion callback. */
void MI_DmaCopy32Async(M2C_UNK dmaNo, M2C_UNK source, M2C_UNK dest, u32 size, M2C_UNK (*arg4)(s32), s32 callbackArg) {
    MIi_CheckDma0SourceAddress(dmaNo, source, size, 0);
    if (size == 0) {
        if (arg4 == NULL) {
            return;
        }
        arg4(callbackArg);
        return;
    }
    MI_WaitDma(dmaNo);
    if (arg4 != NULL) {
        OSi_EnterDmaCallback(dmaNo, arg4, callbackArg);
        MIi_DmaSetParams(dmaNo, source, dest, (size >> 2) | 0xC4000000);
        return;
    }
    MIi_DmaSetParams(dmaNo, source, dest, (size >> 2) | 0x84000000);
}
