/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void Wireless_DebugPrintf(const char *fmt, ...);
extern s32 WM_Enable(void *cb);
extern void OS_SpinWait(u32 n);
extern void WH_StateOutEnable(void);

extern s32 gWhSysState;
extern char data_02135fa0[];
extern char data_021352b8[];
extern volatile s32 gWhStep;
extern u8 data_02140164;
extern volatile s32 data_021401ac;
extern char data_02135f88[];
extern char *data_02135bac[23];
extern char data_02135244[];
extern char data_02135f74[];
extern char data_02135f58[];
extern s32 gWhTimeout;

/* Enables the wireless hardware and waits for completion; returns 1 on success. */
s32 WH_StateInEnable(void) {
    s32 result;
    s32 retries;
    Wireless_DebugPrintf(data_02135fa0, data_021352b8, gWhSysState);
    gWhStep       = 0x2f;
    data_02140164 = 0;
    data_021401ac = 0;
    result        = WM_Enable(WH_StateOutEnable);
    if (result == 0) {
        Wireless_DebugPrintf(data_02135f88);
        return 1;
    }
    if (result != 2) {
        Wireless_DebugPrintf(data_02135f74, data_021352b8,
                             (result >= 0 && result < sizeof(data_02135bac) / sizeof(data_02135bac[0])) ? data_02135bac[result]
                                                                                                        : data_02135244);
        if (gWhSysState != 9) {
            data_021401ac = result;
        }
        return 0;
    }
    Wireless_DebugPrintf(data_02135f58);
    retries = gWhTimeout;
    while (gWhStep != 0x30 && data_021401ac == 0 && retries > 0) {
        OS_SpinWait(0x101d0);
        gWhStep;
        retries--;
    }
    return data_021401ac == 0;
}
