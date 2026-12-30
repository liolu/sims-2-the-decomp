/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020fa26cObj {
    u8 unk_00[0x64];
    s32 unk_64;
} Func020fa26cObj;

M2C_UNK OSi_RescheduleThread();
s32 OS_DisableInterrupts();
M2C_UNK OS_RestoreInterrupts(s32);

/* Library function: wakes one given thread. */
void OS_WakeupThreadDirect(Func020fa26cObj *thread) {
    s32 temp_r4;

    temp_r4        = OS_DisableInterrupts();
    thread->unk_64 = 1;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(temp_r4);
}
