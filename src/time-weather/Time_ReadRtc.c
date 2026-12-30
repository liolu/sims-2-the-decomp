/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK RTC_GetDateTime(s32, s32);
M2C_UNK RTC_GetTime(s32);
M2C_UNK RTC_GetDate();

/* Reads the console clock into dateTime: bit 0 of flags for the time, bit 1 for the date. */
void Time_ReadRtc(s32 dateTime, s32 flags) {
    if ((flags & 3) == 3) {
        RTC_GetDateTime(dateTime, dateTime + 0x10);
        return;
    }
    if (flags & 1) {
        RTC_GetTime(dateTime + 0x10);
        return;
    }
    if (!(flags & 2)) {
        return;
    }
    RTC_GetDate(dateTime);
}
