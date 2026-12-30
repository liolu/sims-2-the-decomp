/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32, s32);

/* Library function: writes the parameters of a DMA channel and waits for it to take them. */
void MIi_DmaSetParams_wait(s32 dmaNo, s32 source, s32 dest, s32 control) {
    // volatile: DMA hardware registers at REG_DMA0SAD (re-read after write)
    volatile s32 *p;
    s32 r;
    s32 t;
    s32 v;

    r                                        = OS_DisableInterrupts();
    t                                        = dmaNo * 12;
    *(volatile s32 *) (0x4000000 + t + 0xB0) = source;
    p                                        = (volatile s32 *) (0x40000B0 + t);
    p[1]                                     = dest;
    p[2]                                     = control;
    v                                        = *(volatile s32 *) 0x40000B0;
    v                                        = *(volatile s32 *) 0x40000B0;
    if (dmaNo == 0) {
        p[0] = 0;
        v    = 0x81400001;
        p[1] = 0;
        p[2] = v;
    }
    OS_RestoreInterrupts(r, v);
}
