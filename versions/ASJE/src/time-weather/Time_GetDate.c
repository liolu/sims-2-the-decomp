/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 y, m, d, w;
} Dt;

s32 FX_ModS32(s32, s32);
s32 FX_DivS32(s32, s32);
extern s32 data_02128750[];
extern s32 data_02128784[];

/* Converts cycleDay time in seconds into four words: year since 2000, month 1 to 12, day, weekday (0 = Sunday),
 * with leap years. */
Dt Time_GetDate(s32 *seconds) {
    Dt date;
    s32 days;
    s32 cycles;
    s32 cycleDay;
    s32 year;
    s32 dayOfYear;
    s32 monthNo;
    s32 monthIndex;
    s32 *monthStarts;

    if (*seconds < 0) {
        days = FX_DivS32(*seconds + 0x80000000, 0x15180);
    } else {
        days = FX_DivS32(*seconds + 0x2D7F, 0x15180) + 0x6117;
    }
    cycles    = days / 1461;
    cycleDay  = FX_ModS32(days, 0x5B5) - 1;
    year      = cycleDay / 365;
    dayOfYear = FX_ModS32(cycleDay, 0x16D);
    if (year <= 0) {
        year = 0;
        dayOfYear += 1;
    }
    monthNo     = 1;
    monthStarts = (year != 0) ? data_02128750 : data_02128784;
    while (monthNo < 12 && dayOfYear >= monthStarts[monthNo]) {
        monthNo++;
    }
    date.y     = year + cycles * 4;
    date.m     = monthNo;
    monthIndex = monthNo - 1;
    date.d     = dayOfYear - monthStarts[monthIndex] + 1;
    date.w     = FX_ModS32(days + 6, 7);
    return date;
}
