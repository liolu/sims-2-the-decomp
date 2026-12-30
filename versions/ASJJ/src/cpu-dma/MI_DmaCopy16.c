/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* MI_DmaCopy16 from projets/rayman-rr/src/donor/MI_DmaCopy16.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned int u32;
typedef volatile u32 vu32;
extern void MIi_DmaSetParams_wait(u32 dmaNo, const void *src, void *dest, u32 ctrl);
extern void MIi_CheckDma0SourceAddress(u32 dmaNo, u32 src, u32 size, u32 dir);

/* Library function: DMA copy in 16-bit units. */
void MI_DmaCopy16(u32 dmaNo, const void *src, void *dest, u32 size) {
    vu32 *cnt;
    if (size == 0) {
        return;
    }
    MIi_CheckDma0SourceAddress(dmaNo, (u32) src, size, 0);
    cnt = &(((vu32 *) REG_DMA0SAD)[(dmaNo) * 3 + 2]);
    while (*cnt & 0x80000000) {
    }
    MIi_DmaSetParams_wait(dmaNo, src, dest, 0x80000000 | (size >> 1));
    while (*cnt & 0x80000000) {
    }
}
extern void MIi_CheckDma0SourceAddress(u32 dmaNo, u32 src, u32 size, u32 dir);
