/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

M2C_UNK OS_DisableInterrupts(void);
void OS_RestoreInterrupts(M2C_UNK);
M2C_UNK RTCi_ReadRawDateTimeAsync(void);

extern M2C_UNK gRtcWork;

/* Library function: reads the date and time asynchronously. */
s32 RTC_GetDateTimeAsync(s32 date, s32 time, s32 callback, s32 callbackArg) {
    s32 temp_r0;

    temp_r0 = OS_DisableInterrupts();
    if (M2C_FIELD(&gRtcWork, s32 *, 0) != 0) {
        OS_RestoreInterrupts(temp_r0);
        return 1;
    }
    M2C_FIELD(&gRtcWork, s32 *, 0) = 1;
    OS_RestoreInterrupts(temp_r0);
    M2C_FIELD(&gRtcWork, s32 *, 0x14) = 2;
    M2C_FIELD(&gRtcWork, s32 *, 0x18) = 0;
    M2C_FIELD(&gRtcWork, s32 *, 8)    = date;
    M2C_FIELD(&gRtcWork, s32 *, 0xC)  = time;
    M2C_FIELD(&gRtcWork, s32 *, 4)    = callback;
    M2C_FIELD(&gRtcWork, s32 *, 0x10) = callbackArg;
    if (RTCi_ReadRawDateTimeAsync() != 0) {
        return 0;
    }
    return 3;
}
