/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK RtcWaitBusy();
s32 RTC_GetDateAsync(M2C_UNK, M2C_UNK *, M2C_UNK);
extern M2C_UNK gRtcWork;
extern M2C_UNK RtcGetResultCallback;

/* Reads the date into dateOut from the console clock, waiting for the ARM7 answer; returns the result code. */
s32 RTC_GetDate(M2C_UNK dateOut) {
    s32 dateAsync;

    dateAsync                         = RTC_GetDateAsync(dateOut, &RtcGetResultCallback, 0);
    M2C_FIELD(&gRtcWork, s32 *, 0x20) = dateAsync;
    if (dateAsync == 0) {
        RtcWaitBusy();
    }
    return M2C_FIELD(&gRtcWork, s32 *, 0x20);
}
