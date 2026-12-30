/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK MicWaitBusy();
s32 MIC_StartAutoSamplingAsync(M2C_UNK, M2C_UNK *, M2C_UNK);
extern M2C_UNK gMicWork;
extern M2C_UNK MicGetResultCallback;

/* Starts continuous microphone recording with the settings param, waits for the ARM7 answer and returns the result
 * code. */
s32 MIC_StartAutoSampling(M2C_UNK param) {
    s32 temp_r0;

    temp_r0                          = MIC_StartAutoSamplingAsync(param, &MicGetResultCallback, 0);
    M2C_FIELD(&gMicWork, s32 *, 0xC) = temp_r0;
    if (temp_r0 == 0) {
        MicWaitBusy();
    }
    return M2C_FIELD(&gMicWork, s32 *, 0xC);
}
