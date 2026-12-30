/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK OSi_RescheduleThread();
M2C_UNK OS_WakeupThread(void *);
M2C_UNK OSi_RemoveThreadFromList(void *);
M2C_UNK OSi_UnlockAllMutex(void *);
M2C_UNK OS_DisableInterrupts();
M2C_UNK OS_Terminate();
extern void **data_02145fe8;
extern M2C_UNK data_02146008;

/* Library function: ends the current thread. */
void OS_ExitThread(void) {
    void *temp_r4;

    OS_DisableInterrupts();
    temp_r4 = *data_02145fe8;
    OSi_UnlockAllMutex(temp_r4);
    OSi_RemoveThreadFromList(temp_r4);
    *((M2C_UNK *) ((s8 *) &data_02146008 + (M2C_FIELD(temp_r4, s32 *, 0x6C) * 4))) = 0;
    M2C_FIELD(temp_r4, s32 *, 0x64)                                                = 2;
    OS_WakeupThread(temp_r4 + 0x90);
    OSi_RescheduleThread();
    OS_Terminate();
}
