/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 OS_DisableInterrupts();
M2C_UNK OS_RestoreInterrupts(s32);
M2C_UNK SNDi_CallAlarmHandler(M2C_UNK);

/* Library function: callback for a PXI FIFO message. */
void PxiFifoCallback(s32 tag, M2C_UNK data) {
    s32 temp_r4;

    temp_r4 = OS_DisableInterrupts();
    SNDi_CallAlarmHandler(data);
    OS_RestoreInterrupts(temp_r4);
}
