/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK OSi_RescheduleThread();
s32 OS_DisableInterrupts();
M2C_UNK OS_RestoreInterrupts(s32);
extern void **data_02145fe8;

/* Library function: puts the current thread to sleep on a thread queue. */
void OS_SleepThread(u16 *queue) {
    s32 temp_r4;
    void *temp_r2;

    temp_r4 = OS_DisableInterrupts();
    temp_r2 = *data_02145fe8;
    if (queue != NULL) {
        *queue |= (u16) (1 << M2C_FIELD(temp_r2, s32 *, 0x6C));
    }
    M2C_FIELD(temp_r2, s32 *, 0x64) = 0;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(temp_r4);
}
