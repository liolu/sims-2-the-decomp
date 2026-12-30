/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Library function: initializes a message queue. */
void OS_InitMessageQueue(void *queue, s32 msgArray, s32 msgCount) {
    M2C_FIELD(queue, s16 *, 0)    = 0;
    M2C_FIELD(queue, s16 *, 2)    = 0;
    M2C_FIELD(queue, s32 *, 4)    = msgArray;
    M2C_FIELD(queue, s32 *, 8)    = msgCount;
    M2C_FIELD(queue, s32 *, 0xC)  = 0;
    M2C_FIELD(queue, s32 *, 0x10) = 0;
}
