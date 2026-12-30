/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK OS_SleepThread(M2C_UNK);
M2C_UNK OS_SetAlarm(M2C_UNK *, u32, M2C_UNK, M2C_UNK *, s32);
M2C_UNK OS_CreateAlarm(M2C_UNK *);
s32 OS_DisableInterrupts();
M2C_UNK OS_RestoreInterrupts(s32);
extern s32 *data_02145fe8;
extern M2C_UNK OSi_SleepAlarmCallback;

/* Puts the current thread to sleep for msec milliseconds, with a temporary alarm that wakes it. */
void OS_Sleep(s32 msec) {
    u8 sp4[0x2C];
    s32 temp_r4;
    OS_CreateAlarm((M2C_UNK *) sp4);
    temp_r4 = OS_DisableInterrupts();
    OS_SetAlarm((M2C_UNK *) sp4, (u32) (msec * 0x82EA) >> 6, 0, &OSi_SleepAlarmCallback, *data_02145fe8);
    OS_SleepThread(0);
    OS_RestoreInterrupts(temp_r4);
}
