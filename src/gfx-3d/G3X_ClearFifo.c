/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* func_02065200 from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSDK/src/gx/g3x.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned int u32;
extern void G3X_ClearFifo(void);
extern void GXi_NopClearFifo128_(void *fifo);

/* Clears the geometry FIFO and waits until the 3D engine is idle. */
void G3X_ClearFifo(void) {
    GXi_NopClearFifo128_((void *) REG_GXFIFO);
    while ((*(volatile u32 *) REG_GXSTAT) & 0x8000000) {
    }
}
