/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK OSi_RescheduleThread();
s32 OS_DisableInterrupts();
M2C_UNK OS_RestoreInterrupts(s32);

/* Library function: wakes one given thread. */
void OS_WakeupThreadDirect(void *thread) {
    s32 temp_r4;

    temp_r4                        = OS_DisableInterrupts();
    M2C_FIELD(thread, s32 *, 0x64) = 1;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(temp_r4);
}
