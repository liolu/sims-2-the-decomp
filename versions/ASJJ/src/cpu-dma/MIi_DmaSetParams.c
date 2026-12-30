/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

s32 OS_DisableInterrupts(s32, s32, s32, s32);
void OS_RestoreInterrupts(s32);

/* Library function: writes the parameters of a DMA channel. */
void MIi_DmaSetParams(s32 dmaNo, s32 source, s32 dest, s32 control) {
    s32 r;
    s32 t;
    u8 *p;
    r                          = OS_DisableInterrupts(dmaNo, source, dest, control);
    t                          = dmaNo * 12;
    *(s32 *) (REG_DMA0SAD + t) = source;
    p                          = (u8 *) (t + REG_DMA0SAD);
    *(s32 *) (p + 4)           = dest;
    *(s32 *) (p + 8)           = control;
    OS_RestoreInterrupts(r);
}
