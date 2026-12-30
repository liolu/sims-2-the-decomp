/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 IsVramTransferTaskQueueEmpty_();
u16 GetNextIndex_(void *, u16);

/* Library function: removes the first task from the VRAM transfer queue. */
s32 NNSi_GfdPopVramTransferTaskQueue(void *queue) {
    if (IsVramTransferTaskQueueEmpty_() != 0) {
        return 0;
    }
    M2C_FIELD(queue, u16 *, 8)   = GetNextIndex_(queue, M2C_FIELD(queue, u16 *, 8));
    M2C_FIELD(queue, u16 *, 0xC) = (u16) (M2C_FIELD(queue, u16 *, 0xC) - 1);
    return 1;
}
