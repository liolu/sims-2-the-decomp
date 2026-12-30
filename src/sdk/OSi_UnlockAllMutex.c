/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK OS_WakeupThread();
void *OSi_DequeueHead(void *);

/* Library function: unlocks all the mutexes held by a thread. */
void OSi_UnlockAllMutex(void *thread) {
    void *temp_r0;

    if (M2C_FIELD(thread, s32 *, 0x7C) == 0) {
        return;
    }
    do {
        temp_r0                      = OSi_DequeueHead(thread);
        M2C_FIELD(temp_r0, s32 *, 8) = 0;
        M2C_FIELD(temp_r0, s32 *, 4) = 0;
        OS_WakeupThread();
    } while (M2C_FIELD(thread, s32 *, 0x7C) != 0);
}
