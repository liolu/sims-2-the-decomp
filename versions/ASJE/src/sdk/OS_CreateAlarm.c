#include "m2c.h"

/* Prepares an alarm before its use: zeroes the callback (+0x00) and the tag (+0x08). */
void OS_CreateAlarm(void *alarm) {
    M2C_FIELD(alarm, s32 *, 0) = 0;
    M2C_FIELD(alarm, s32 *, 8) = 0;
}
