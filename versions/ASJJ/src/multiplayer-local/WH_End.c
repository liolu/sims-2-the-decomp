/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void Wireless_DebugPrintf();
extern void OS_SpinWait(s32);
extern s32 WM_End(void *);
extern u8 data_02135670[];
extern u8 data_02135750;
extern u8 data_02135758;
extern u8 data_02135760;
extern s32 gWhTimeout;
extern volatile s32 gWhStep;
extern s32 gWhSysState;
extern s32 data_0213fcd4;
extern u8 WH_StateOutEnd;

/* Fully stops the wireless module (WM_End) and waits for completion; returns 1 on success. */
s32 WH_End(void) {
    s32 result;
    s32 retries;
    void *stateName;

    enum {
        KK = 3
    } k;
    Wireless_DebugPrintf(&data_02135750);
    Wireless_DebugPrintf(&data_02135758, ((void **) data_02135670)[gWhSysState]);
    k           = 3;
    stateName   = ((void **) data_02135670)[k];
    gWhSysState = k;
    Wireless_DebugPrintf(&data_02135760, stateName);
    result = WM_End(&WH_StateOutEnd);
    if (result == 0) {
        return 1;
    }
    if (result == 2) {
        retries = gWhTimeout;
        while (gWhStep != 9 && data_0213fcd4 == 0 && retries > 0) {
            OS_SpinWait(0x101D0);
            (void) gWhStep;
            retries -= 1;
        }
        return data_0213fcd4 == 0;
    }
    return 0;
}
