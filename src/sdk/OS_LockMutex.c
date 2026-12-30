/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK OS_SleepThread(void *);
M2C_UNK OSi_EnqueueTail(void *, void *);
s32 OS_DisableInterrupts();
M2C_UNK OS_RestoreInterrupts(s32);
extern M2C_UNK gOsThreadInfo;

/* Library function: locks a mutex, waiting if needed. */
void OS_LockMutex(void *mutex) {
    s32 temp_r4;
    void *temp_r0;
    void *temp_r7;

    temp_r4 = OS_DisableInterrupts();
    temp_r7 = M2C_FIELD(&gOsThreadInfo, void **, 8);
loop_1:
    temp_r0 = M2C_FIELD(mutex, void **, 4);
    if (temp_r0 == NULL) {
        M2C_FIELD(mutex, void **, 4) = temp_r7;
        M2C_FIELD(mutex, s32 *, 8)   = (s32) (M2C_FIELD(mutex, s32 *, 8) + 1);
        OSi_EnqueueTail(temp_r7, mutex);
    } else if (temp_r0 == temp_r7) {
        M2C_FIELD(mutex, s32 *, 8) = (s32) (M2C_FIELD(mutex, s32 *, 8) + 1);
    } else {
        M2C_FIELD(temp_r7, void **, 0x78) = mutex;
        OS_SleepThread(mutex);
        M2C_FIELD(temp_r7, void **, 0x78) = NULL;
        goto loop_1;
    }
    OS_RestoreInterrupts(temp_r4);
}
