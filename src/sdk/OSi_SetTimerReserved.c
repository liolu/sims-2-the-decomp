#include "globals.h"
#include "m2c.h"

/* Library function: marks a timer as reserved. */
void OSi_SetTimerReserved(s32 arg0) {
    data_021462f0 |= 1 << arg0;
}
