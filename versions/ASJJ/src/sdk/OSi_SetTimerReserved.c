#include "m2c.h"

extern u16 data_02145e10;

/* Library function: marks a timer as reserved. */
void OSi_SetTimerReserved(s32 arg0) {
    data_02145e10 |= 1 << arg0;
}
