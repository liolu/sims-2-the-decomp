#include "m2c.h"

/* Library function: returns the last entry of the VRAM transfer task queue. */
s32 NNSi_GfdGetEndVramTransferTaskQueue(void *queue) {
    return M2C_FIELD(queue, s32 *, 0) + (M2C_FIELD(queue, u16 *, 0xA) * 0x10);
}
