/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK RtcWaitBusy();
s32 RTC_GetTimeAsync(M2C_UNK, M2C_UNK *, M2C_UNK);
extern M2C_UNK gRtcWork;
extern M2C_UNK RtcGetResultCallback;

/* Library function: reads the time and waits. */
s32 RTC_GetTime(M2C_UNK time) {
    s32 timeAsync;

    timeAsync                         = RTC_GetTimeAsync(time, &RtcGetResultCallback, 0);
    M2C_FIELD(&gRtcWork, s32 *, 0x20) = timeAsync;
    if (timeAsync == 0) {
        RtcWaitBusy();
    }
    return M2C_FIELD(&gRtcWork, s32 *, 0x20);
}
