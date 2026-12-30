/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

void Wireless_DebugPrintf(const char *fmt, ...);
s32 WM_EndScan(void (*cb)(void));
void OS_SpinWait(u32 t);
void WH_StateOutEndScan(void);

extern s32 gWhSysState;
extern const char *data_02135670[];
extern const char data_02135758[];
extern const char data_02135760[];
extern const char data_02135fc4[];
extern const char data_02134e30[];
extern s32 gWhStep;
extern s32 data_0213fcd4;
extern const char *data_02135698[23];
extern const char data_02134d30[];
extern const char data_02135fb0[];
extern s32 gWhTimeout;

/* Stops the current host scan and waits for completion; returns 1 on success or if no scan was active. */
s32 WH_EndScan(void) {
    s32 result;
    s32 retries;

    if (gWhSysState != 2) {
        return 1;
    }
    Wireless_DebugPrintf(data_02135758, data_02135670[gWhSysState]);
    gWhSysState = 3;
    Wireless_DebugPrintf(data_02135760, data_02135670[gWhSysState]);
    Wireless_DebugPrintf(data_02135fc4, data_02134e30, gWhSysState);
    gWhStep       = 0x16;
    data_0213fcd4 = 0;
    result        = WM_EndScan(WH_StateOutEndScan);
    if (result == 0) {
        return 1;
    }
    if (result != 2) {
        Wireless_DebugPrintf(data_02135fb0, data_02134e30,
                             (result >= 0 && result < sizeof(data_02135698) / sizeof(data_02135698[0])) ? data_02135698[result]
                                                                                                        : data_02134d30);
        if (gWhSysState != 9) {
            data_0213fcd4 = result;
        }
        return 0;
    }
    retries = gWhTimeout;
    while (gWhStep != 0x17 && data_0213fcd4 == 0 && retries > 0) {
        OS_SpinWait(0x101D0);
        *(volatile s32 *) &gWhStep;
        retries--;
    }
    return data_0213fcd4 == 0;
}
