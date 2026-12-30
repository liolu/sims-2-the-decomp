#include "m2c.h"

/* Library function: tells whether the VRAM transfer task queue is empty. */
s32 IsVramTransferTaskQueueEmpty_(void *queue) {
    if (M2C_FIELD(queue, u16 *, 0xC) == 0) {
        return 1;
    }
    return 0;
}
