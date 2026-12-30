#include "m2c.h"

/* Library function: tells whether the VRAM transfer task queue is full. */
s32 IsVramTransferTaskQueueFull_(void *queue) {
    if (M2C_FIELD(queue, u16 *, 0xC) == M2C_FIELD(queue, s32 *, 4)) {
        return 1;
    }
    return 0;
}
