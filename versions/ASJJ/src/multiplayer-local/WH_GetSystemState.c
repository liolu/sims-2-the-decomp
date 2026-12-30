#include "m2c.h"

extern s32 gWhSysState;

/* Returns the wireless module state: 1 idle, 2 scanning, 3 busy, 4 connected, 5 data sharing, 6 key sharing, 7
 * channel measured, 9 error. */
s32 WH_GetSystemState(void) {
    return gWhSysState;
}
