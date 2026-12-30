#include "m2c.h"

typedef struct Func0204D1A0Obj {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u32 unk_10;
} Func0204D1A0Obj;

/* Returns the period of the day: 0 morning (6 to 9 h), 1 day (10 to 16 h), 2 evening (17 to 19 h), 3 night. */
s32 Time_GetDayPeriod(void *clock) {
    Func0204D1A0Obj *obj = clock;
    u32 value            = obj->unk_10;

    if (value < 6) {
        return 3;
    }
    if (value < 10) {
        return 0;
    }
    if (value < 17) {
        return 1;
    }
    if (value < 20) {
        return 2;
    }
    return 3;
}
