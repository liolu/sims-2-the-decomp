/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void Wireless_DebugPrintf(const char *fmt, ...);
extern s32 WM_Enable(void *cb);
extern void OS_SpinWait(u32 n);
extern void WH_StateOutEnable(void);

extern s32 gWhSysState;
extern char data_02135e60[];
extern char data_02135178[];
extern volatile s32 gWhStep;
extern u8 data_02140024;
extern volatile s32 data_0214006c;
extern char data_02135e48[];
extern char *data_02135a6c[23];
extern char data_02135104[];
extern char data_02135e34[];
extern char data_02135e18[];
extern s32 gWhTimeout;

/* Enables the wireless hardware and waits for completion; returns 1 on success. */
s32 WH_StateInEnable(void) {
    s32 result;
    s32 retries;
    Wireless_DebugPrintf(data_02135e60, data_02135178, gWhSysState);
    gWhStep       = 0x2f;
    data_02140024 = 0;
    data_0214006c = 0;
    result        = WM_Enable(WH_StateOutEnable);
    if (result == 0) {
        Wireless_DebugPrintf(data_02135e48);
        return 1;
    }
    if (result != 2) {
        Wireless_DebugPrintf(data_02135e34, data_02135178,
                             (result >= 0 && result < sizeof(data_02135a6c) / sizeof(data_02135a6c[0])) ? data_02135a6c[result]
                                                                                                        : data_02135104);
        if (gWhSysState != 9) {
            data_0214006c = result;
        }
        return 0;
    }
    Wireless_DebugPrintf(data_02135e18);
    retries = gWhTimeout;
    while (gWhStep != 0x30 && data_0214006c == 0 && retries > 0) {
        OS_SpinWait(0x101d0);
        gWhStep;
        retries--;
    }
    return data_0214006c == 0;
}
