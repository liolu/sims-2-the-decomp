/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

M2C_UNK OS_DisableInterrupts(void);
void OS_RestoreInterrupts(M2C_UNK);

extern s32 gPmWork;

/* Library function: locks power management. */
s32 PMi_Lock(void) {
    s32 temp_r0;

    temp_r0 = OS_DisableInterrupts();
    if (gPmWork != 0) {
        OS_RestoreInterrupts(temp_r0);
        return 0;
    }
    gPmWork = 1;
    OS_RestoreInterrupts(temp_r0);
    return 1;
}
