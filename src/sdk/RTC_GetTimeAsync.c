/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

M2C_UNK OS_DisableInterrupts(void);
void OS_RestoreInterrupts(M2C_UNK);
M2C_UNK RTCi_ReadRawTimeAsync(void);

extern M2C_UNK gRtcWork;

/* Library function: reads the time asynchronously. */
s32 RTC_GetTimeAsync(s32 time, s32 callback, s32 callbackArg) {
    s32 temp_r0;

    temp_r0 = OS_DisableInterrupts();
    if (M2C_FIELD(&gRtcWork, s32 *, 0) != 0) {
        OS_RestoreInterrupts(temp_r0);
        return 1;
    }
    M2C_FIELD(&gRtcWork, s32 *, 0) = 1;
    OS_RestoreInterrupts(temp_r0);
    M2C_FIELD(&gRtcWork, s32 *, 0x14) = 1;
    M2C_FIELD(&gRtcWork, s32 *, 0x18) = 0;
    M2C_FIELD(&gRtcWork, s32 *, 8)    = time;
    M2C_FIELD(&gRtcWork, s32 *, 4)    = callback;
    M2C_FIELD(&gRtcWork, s32 *, 0x10) = callbackArg;
    if (RTCi_ReadRawTimeAsync() != 0) {
        return 0;
    }
    return 3;
}
