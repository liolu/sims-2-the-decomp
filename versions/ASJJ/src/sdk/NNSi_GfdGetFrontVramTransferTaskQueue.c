#include "m2c.h"

/* Library function: returns the first entry of the VRAM transfer task queue. */
s32 NNSi_GfdGetFrontVramTransferTaskQueue(void *queue) {
    return M2C_FIELD(queue, s32 *, 0) + (M2C_FIELD(queue, u16 *, 8) * 0x10);
}
