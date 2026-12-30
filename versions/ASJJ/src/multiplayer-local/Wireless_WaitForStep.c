/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 gWhTimeout;
extern s32 data_0213fcd4;
extern volatile u32 gWhStep;

void OS_SpinWait(u32 arg0);

/* Waits until the wireless step reaches value; returns 0 on error or timeout. */
s32 Wireless_WaitForStep(u32 value) {
    s32 retries = gWhTimeout;

    while (gWhStep != value && data_0213fcd4 == 0 && retries > 0) {
        OS_SpinWait(0x101D0);
        gWhStep;
        retries--;
    }
    if (data_0213fcd4 != 0 || retries == 0) {
        return 0;
    }
    return 1;
}
