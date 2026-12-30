/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

extern void MIi_DmaSetParams(s32, s32, s32, s32);
extern void MIi_CheckDma0SourceAddress(s32, s32, u32, s32);

/* Library function: sends geometry commands to the 3D engine by DMA. */
s32 MI_SendGXCommand(s32 dmaNo, s32 source, u32 size) {
    // volatile: DMA channel control register (0x040000B8 + ch * 12), busy bit polled
    volatile u32 *reg;
    u32 n;
    u32 c;
    s32 r;

    n = size;
    if (n == 0) {
        return dmaNo;
    }
    MIi_CheckDma0SourceAddress(dmaNo, source, size, 0);
    reg = (volatile u32 *) REG_DMA0SAD + (dmaNo * 3 + 2);
    do {
    } while ((*reg & 0x80000000) != 0);
    if (n != 0) {
        do {
            if (n > 0x1D8) {
                c = 0x1D8;
            } else {
                c = n;
            }
            MIi_DmaSetParams(dmaNo, source, REG_GXFIFO, 0x84400000 | (c >> 2));
            n -= c;
            source += c;
        } while (n != 0);
    }
    do {
        r = *reg & 0x80000000;
    } while (r != 0);
    return r;
}
