/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

void Wireless_DebugPrintf(const char *fmt, ...);
s32 WM_EndScan(void (*cb)(void));
void OS_SpinWait(u32 t);
void WH_StateOutEndScan(void);

extern s32 gWhSysState;
extern const char *data_02135b84[];
extern const char data_02135c6c[];
extern const char data_02135c74[];
extern const char data_021364d8[];
extern const char data_02135344[];
extern s32 gWhStep;
extern s32 data_021401ac;
extern const char *data_02135bac[23];
extern const char data_02135244[];
extern const char data_021364c4[];
extern s32 gWhTimeout;

/* Stops the current host scan and waits for completion; returns 1 on success or if no scan was active. */
s32 WH_EndScan(void) {
    s32 result;
    s32 retries;

    if (gWhSysState != 2) {
        return 1;
    }
    Wireless_DebugPrintf(data_02135c6c, data_02135b84[gWhSysState]);
    gWhSysState = 3;
    Wireless_DebugPrintf(data_02135c74, data_02135b84[gWhSysState]);
    Wireless_DebugPrintf(data_021364d8, data_02135344, gWhSysState);
    gWhStep       = 0x16;
    data_021401ac = 0;
    result        = WM_EndScan(WH_StateOutEndScan);
    if (result == 0) {
        return 1;
    }
    if (result != 2) {
        Wireless_DebugPrintf(data_021364c4, data_02135344,
                             (result >= 0 && result < sizeof(data_02135bac) / sizeof(data_02135bac[0])) ? data_02135bac[result]
                                                                                                        : data_02135244);
        if (gWhSysState != 9) {
            data_021401ac = result;
        }
        return 0;
    }
    retries = gWhTimeout;
    while (gWhStep != 0x17 && data_021401ac == 0 && retries > 0) {
        OS_SpinWait(0x101D0);
        *(volatile s32 *) &gWhStep;
        retries--;
    }
    return data_021401ac == 0;
}
