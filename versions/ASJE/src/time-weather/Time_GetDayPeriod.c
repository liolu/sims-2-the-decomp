#include "m2c.h"

/* Returns the period of the day: 0 morning (6 to 9 h), 1 day (10 to 16 h), 2 evening (17 to 19 h), 3 night. */
s32 Time_GetDayPeriod(void *clock) {
    u32 temp_r0;

    temp_r0 = M2C_FIELD(clock, u32 *, 0x10);
    if (temp_r0 < 6U) {
        return 3;
    }
    if (temp_r0 < 0xAU) {
        return 0;
    }
    if (temp_r0 < 0x11U) {
        return 1;
    }
    if (temp_r0 < 0x14U) {
        return 2;
    }
    return 3;
}
