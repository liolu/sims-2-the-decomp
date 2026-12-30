/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

void Wireless_DebugPrintf(const char *fmt, ...);
s32 WM_Disconnect(void (*cb)(void *), u32 a);
void OS_SpinWait(s32);
void WH_StateOutEndChild(void *);

extern s32 gWhSysState;
extern volatile s32 gWhStep;
extern s32 data_021401ac;
extern s32 gWhTimeout;
extern char data_021368e8[];
extern char data_021353a8[];
extern char *data_02135b84[];
extern char data_02135c6c[];
extern char data_02135c74[];
extern char data_021368d0[];
extern char *data_02135bac[23];
extern char data_02135244[];
extern char data_021368bc[];
extern char data_021368a0[];

static inline void ChangeState(s32 s) {
    Wireless_DebugPrintf(data_02135c6c, data_02135b84[gWhSysState]);
    gWhSysState = s;
    Wireless_DebugPrintf(data_02135c74, data_02135b84[gWhSysState]);
}

/* Disconnects the client from the host and waits for completion; returns 1 on success or if already disconnected. */
s32 WH_StateInEndChild(void) {
    s32 result;
    s32 retries;

    Wireless_DebugPrintf(data_021368e8, data_021353a8, gWhSysState);
    gWhStep       = 10;
    data_021401ac = 0;
    result        = WM_Disconnect(WH_StateOutEndChild, 0);
    if (result == 0) {
        ChangeState(3);
        return 1;
    }
    if (result != 2) {
        if (gWhSysState == 8) {
            Wireless_DebugPrintf(data_021368d0);
            ChangeState(3);
            return 1;
        }
        Wireless_DebugPrintf(data_021368bc, data_021353a8,
                             (result >= 0 && result < sizeof(data_02135bac) / sizeof(data_02135bac[0])) ? data_02135bac[result]
                                                                                                        : data_02135244);
        if (gWhSysState != 9) {
            data_021401ac = result;
        }
        return 0;
    }
    Wireless_DebugPrintf(data_021368a0);
    ChangeState(3);
    retries = gWhTimeout;
    while (gWhStep != 11 && data_021401ac == 0 && retries > 0) {
        OS_SpinWait(0x101d0);
        gWhStep;
        retries--;
    }
    return data_021401ac == 0;
}
