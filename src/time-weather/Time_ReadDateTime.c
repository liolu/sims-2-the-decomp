#include "m2c.h"

M2C_UNK RTC_GetDateTime(s32, s32);

/* Reads both the date and the time of the console into structure dateTime. */
void Time_ReadDateTime(s32 dateTime) {
    RTC_GetDateTime(dateTime, dateTime + 0x10);
}
