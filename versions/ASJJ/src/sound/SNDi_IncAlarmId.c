#include "m2c.h"

extern M2C_UNK data_02147980;

/* Sound library: increments the id of alarm alarmNo so that pending notifications are ignored. */
void SNDi_IncAlarmId(s32 alarmNo) {
    s32 alarm;

    alarm                     = (alarmNo * 0xC) + (s32) &data_02147980;
    M2C_FIELD(alarm, u8 *, 8) = (u8) (M2C_FIELD(alarm, u8 *, 8) + 1);
}
