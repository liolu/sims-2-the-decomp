/* compiler: 1.2/sp2p3 */
#include "nds_regs.h"
typedef struct Func01ffe084Dma {
    // volatile: DMA source register (0x040000B0 + ch * 12)
    volatile unsigned src;
    // volatile: DMA destination register (0x040000B4 + ch * 12)
    volatile unsigned dst;
    // volatile: DMA control register (0x040000B8 + ch * 12)
    volatile unsigned cnt;
} Func01ffe084Dma;

/* Library function: writes the parameters of a DMA channel and waits, without disabling interrupts. */
int MIi_DmaSetParams_wait_noInt(int dmaNo, unsigned a, unsigned dest, unsigned c) {
    Func01ffe084Dma *d = (Func01ffe084Dma *) (REG_DMA0SAD + dmaNo * 12);
    d->src             = a;
    d->dst             = dest;
    d->cnt             = c;
    *(volatile unsigned *) REG_DMA0SAD;
    *(volatile unsigned *) REG_DMA0SAD;
    if (dmaNo == 0) {
        d->src = 0;
        d->dst = 0;
        d->cnt = 0x81400001;
    }
    *(volatile unsigned *) REG_DMA0SAD;
    return *(volatile unsigned *) REG_DMA0SAD;
}
