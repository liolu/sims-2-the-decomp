/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 IsVramTransferTaskQueueFull_();
u16 GetNextIndex_(void *, u16);

/* Library function: adds a task to the VRAM transfer queue. */
s32 NNSi_GfdPushVramTransferTaskQueue(void *queue) {
    if (IsVramTransferTaskQueueFull_() != 0) {
        return 0;
    }
    M2C_FIELD(queue, u16 *, 0xA) = GetNextIndex_(queue, M2C_FIELD(queue, u16 *, 0xA));
    M2C_FIELD(queue, u16 *, 0xC) = (u16) (M2C_FIELD(queue, u16 *, 0xC) + 1);
    return 1;
}
