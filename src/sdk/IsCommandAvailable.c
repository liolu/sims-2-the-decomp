/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

M2C_UNK OS_IsRunOnEmulator(void);
M2C_UNK OS_DisableInterrupts(void);
void OS_RestoreInterrupts(M2C_UNK);

/* Nintendo SDK library function: tells whether a command can be sent. */
s32 IsCommandAvailable(void) {
    s32 temp_r0;
    s32 temp_r4;

    if (OS_IsRunOnEmulator() == 0) {
        return 1;
    }
    temp_r0             = OS_DisableInterrupts();
    *(s32 *) 0x04FFF200 = 0x10;
    temp_r4             = *(s32 *) 0x04FFF200;
    OS_RestoreInterrupts(temp_r0);
    if (temp_r4 != 0) {
        return 1;
    }
    return 0;
}
