/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

void Wireless_DebugPrintf(const char *fmt, ...);
s32 WM_EndScan(void (*cb)(void));
void OS_SpinWait(u32 t);
void WH_StateOutEndScan(void);

extern s32 gWhSysState;
extern const char *data_02135a44[];
extern const char data_02135b2c[];
extern const char data_02135b34[];
extern const char data_02136398[];
extern const char data_02135204[];
extern s32 gWhStep;
extern s32 data_0214006c;
extern const char *data_02135a6c[23];
extern const char data_02135104[];
extern const char data_02136384[];
extern s32 gWhTimeout;

/* Stops the current host scan and waits for completion; returns 1 on success or if no scan was active. */
s32 WH_EndScan(void) {
    s32 result;
    s32 retries;

    if (gWhSysState != 2) {
        return 1;
    }
    Wireless_DebugPrintf(data_02135b2c, data_02135a44[gWhSysState]);
    gWhSysState = 3;
    Wireless_DebugPrintf(data_02135b34, data_02135a44[gWhSysState]);
    Wireless_DebugPrintf(data_02136398, data_02135204, gWhSysState);
    gWhStep       = 0x16;
    data_0214006c = 0;
    result        = WM_EndScan(WH_StateOutEndScan);
    if (result == 0) {
        return 1;
    }
    if (result != 2) {
        Wireless_DebugPrintf(data_02136384, data_02135204,
                             (result >= 0 && result < sizeof(data_02135a6c) / sizeof(data_02135a6c[0])) ? data_02135a6c[result]
                                                                                                        : data_02135104);
        if (gWhSysState != 9) {
            data_0214006c = result;
        }
        return 0;
    }
    retries = gWhTimeout;
    while (gWhStep != 0x17 && data_0214006c == 0 && retries > 0) {
        OS_SpinWait(0x101D0);
        *(volatile s32 *) &gWhStep;
        retries--;
    }
    return data_0214006c == 0;
}
