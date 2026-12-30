/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK RtcWaitBusy();
s32 RTC_GetDateTimeAsync(M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);
extern M2C_UNK gRtcWork;
extern M2C_UNK RtcGetResultCallback;

/* Reads the date into dateOut and the time into time from the console clock, waiting for the answer; returns the
 * result code. */
s32 RTC_GetDateTime(M2C_UNK dateOut, M2C_UNK time) {
    s32 dateTimeAsync;

    dateTimeAsync                     = RTC_GetDateTimeAsync(dateOut, time, &RtcGetResultCallback, 0);
    M2C_FIELD(&gRtcWork, s32 *, 0x20) = dateTimeAsync;
    if (dateTimeAsync == 0) {
        RtcWaitBusy();
    }
    return M2C_FIELD(&gRtcWork, s32 *, 0x20);
}
