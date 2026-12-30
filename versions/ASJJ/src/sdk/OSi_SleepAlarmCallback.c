#include "m2c.h"

M2C_UNK OS_WakeupThreadDirect();

/* Callback of the alarm set by OS_Sleep: wakes directly the sleeping thread received as argument. */
void OSi_SleepAlarmCallback(void) {
    OS_WakeupThreadDirect();
}
