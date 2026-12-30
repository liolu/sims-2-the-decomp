#include "m2c.h"

extern u16 data_021461b0;

/* Library function: marks a timer as reserved. */
void OSi_SetTimerReserved(s32 arg0) {
    data_021461b0 |= 1 << arg0;
}
