#include "m2c.h"

/* Library function: empties a task queue. */
void ResetTaskQueue_(void *queue) {
    M2C_FIELD(queue, volatile u16 *, 0xA)  = 0U;
    M2C_FIELD(queue, volatile u16 *, 8)    = (u16) M2C_FIELD(queue, volatile u16 *, 0xA);
    M2C_FIELD(queue, volatile s16 *, 0xC)  = 0;
    M2C_FIELD(queue, volatile s32 *, 0x10) = 0;
}
