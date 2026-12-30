/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK NNS_GfdInitVramTransferManager(s32, M2C_UNK);
M2C_UNK OS_DisableIrqMask(M2C_UNK);
M2C_UNK OS_EnableIrqMask(M2C_UNK);

/* Reinitialises, with interrupts off, the queue of VRAM copies (24 tasks at +0x600), cancelling the pending
 * transfers. */
void Render3D_ResetVramTransfers(s32 renderer) {
    OS_DisableIrqMask(1);
    NNS_GfdInitVramTransferManager(renderer + 0x600, 0x18);
    OS_EnableIrqMask(1);
}
