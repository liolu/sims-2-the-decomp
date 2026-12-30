#include "m2c.h"

M2C_UNK RTC_GetDateTimeAsync(s32, s32, M2C_UNK, s32);

/* Starts an asynchronous read of the console date (dateTime) and time (dateTime+0x10); callback = completion
 * callback. */
void Time_ReadRtcAsync(s32 dateTime, M2C_UNK callback) {
    RTC_GetDateTimeAsync(dateTime, dateTime + 0x10, callback, dateTime);
}
