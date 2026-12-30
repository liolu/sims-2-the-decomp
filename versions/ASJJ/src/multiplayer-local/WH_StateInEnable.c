/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void Wireless_DebugPrintf(const char *fmt, ...);
extern s32 WM_Enable(void *cb);
extern void OS_SpinWait(u32 n);
extern void WH_StateOutEnable(void);

extern s32 gWhSysState;
extern char data_02135a8c[];
extern char data_02134da4[];
extern volatile s32 gWhStep;
extern u8 data_0213fc8c;
extern volatile s32 data_0213fcd4;
extern char data_02135a74[];
extern char *data_02135698[23];
extern char data_02134d30[];
extern char data_02135a60[];
extern char data_02135a44[];
extern s32 gWhTimeout;

/* Enables the wireless hardware and waits for completion; returns 1 on success. */
s32 WH_StateInEnable(void) {
    s32 result;
    s32 retries;
    Wireless_DebugPrintf(data_02135a8c, data_02134da4, gWhSysState);
    gWhStep       = 0x2f;
    data_0213fc8c = 0;
    data_0213fcd4 = 0;
    result        = WM_Enable(WH_StateOutEnable);
    if (result == 0) {
        Wireless_DebugPrintf(data_02135a74);
        return 1;
    }
    if (result != 2) {
        Wireless_DebugPrintf(data_02135a60, data_02134da4,
                             (result >= 0 && result < sizeof(data_02135698) / sizeof(data_02135698[0])) ? data_02135698[result]
                                                                                                        : data_02134d30);
        if (gWhSysState != 9) {
            data_0213fcd4 = result;
        }
        return 0;
    }
    Wireless_DebugPrintf(data_02135a44);
    retries = gWhTimeout;
    while (gWhStep != 0x30 && data_0213fcd4 == 0 && retries > 0) {
        OS_SpinWait(0x101d0);
        gWhStep;
        retries--;
    }
    return data_0213fcd4 == 0;
}
