/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

M2C_UNK OS_DisableInterrupts(void);
void OS_RestoreInterrupts(M2C_UNK);

extern s32 data_02146390;
extern s32 data_02146394;

/* Sound library: appends command command to the list of commands to send. */
void SND_PushCommand(s32 command) {
    s32 irqState;

    irqState = OS_DisableInterrupts();
    if (data_02146394 == 0) {
        data_02146394 = command;
        data_02146390 = command;
    } else {
        *(M2C_UNK *) data_02146394 = command;
        data_02146394              = command;
    }
    *(M2C_UNK *) command = 0;
    OS_RestoreInterrupts(irqState);
}
