/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

M2C_UNK OS_DisableInterrupts(void);
void OS_RestoreInterrupts(M2C_UNK);
M2C_UNK MicStopAutoSampling(void);

extern M2C_UNK gMicWork;

/* Library function: stops continuous microphone recording asynchronously. */
s32 MIC_StopAutoSamplingAsync(s32 callback, s32 callbackArg) {
    s32 temp_r0;

    temp_r0 = OS_DisableInterrupts();
    if (M2C_FIELD(&gMicWork, s32 *, 0) != 0) {
        OS_RestoreInterrupts(temp_r0);
        return 1;
    }
    M2C_FIELD(&gMicWork, s32 *, 0) = 1;
    OS_RestoreInterrupts(temp_r0);
    M2C_FIELD(&gMicWork, s32 *, 4) = callback;
    M2C_FIELD(&gMicWork, s32 *, 8) = callbackArg;
    if (MicStopAutoSampling() != 0) {
        return 0;
    }
    return 3;
}
