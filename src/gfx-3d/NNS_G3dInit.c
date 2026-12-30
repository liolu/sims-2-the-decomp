/* compiler: 1.2/sp2p3  */
#include "m2c.h"
#include "nds_regs.h"

M2C_UNK NNS_G3dGlbInit();
M2C_UNK G3X_Init();

/* Initialises the 3D engine and the global 3D state. */
void NNS_G3dInit(void) {
    G3X_Init();
    NNS_G3dGlbInit();
    *(s32 *) REG_GXSTAT = (*(s32 *) REG_GXSTAT & ~0xC0000000) | 0x80000000;
}
