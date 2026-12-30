/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

M2C_UNK OS_DisableInterrupts(void);
void OS_RestoreInterrupts(M2C_UNK);

extern u32 data_0214638c;

/* Sound library: returns 1 if the command list with tag tag has been processed. */
s32 SND_IsFinishedCommandTag(s32 tag) {
    s32 irqState;
    s32 finished;

    irqState = OS_DisableInterrupts();
    if ((u32) tag > (u32) data_0214638c) {
        if ((u32) (tag - data_0214638c) < 0x80000000U) {
            finished = 0;
        } else {
            finished = 1;
        }
    } else if ((u32) (data_0214638c - tag) < 0x80000000U) {
        finished = 1;
    } else {
        finished = 0;
    }
    OS_RestoreInterrupts(irqState);
    return finished;
}
