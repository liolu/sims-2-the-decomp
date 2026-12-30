/* compiler: 1.2/sp2p3 */
#include "nds_regs.h"
typedef struct {
    volatile unsigned src;
    volatile unsigned dst;
    volatile unsigned cnt;
} DMA;

/* Library function: writes the parameters of a DMA channel and waits, without disabling interrupts. */
int MIi_DmaSetParams_wait_noInt(int dmaNo, unsigned source, unsigned dest, unsigned control) {
    DMA *d = (DMA *) (REG_DMA0SAD + dmaNo * 12);
    unsigned v;
    d->src = source;
    d->dst = dest;
    d->cnt = control;
    v      = *(volatile unsigned *) REG_DMA0SAD;
    v      = *(volatile unsigned *) REG_DMA0SAD;
    if (dmaNo == 0) {
        d->src = 0;
        d->dst = 0;
        d->cnt = 0x81400001;
    }
    v = *(volatile unsigned *) REG_DMA0SAD;
    return *(volatile unsigned *) REG_DMA0SAD;
}
