/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

void Wireless_DebugPrintf(const char *fmt, ...);
s32 WM_Disconnect(void (*cb)(void *), u32 a);
void OS_SpinWait(s32);
void WH_StateOutEndChild(void *);

extern s32 gWhSysState;
extern volatile s32 gWhStep;
extern s32 data_0213fcd4;
extern s32 gWhTimeout;
extern char data_021363d4[];
extern char data_02134e94[];
extern char *data_02135670[];
extern char data_02135758[];
extern char data_02135760[];
extern char data_021363bc[];
extern char *data_02135698[23];
extern char data_02134d30[];
extern char data_021363a8[];
extern char data_0213638c[];

static inline void ChangeState(s32 s) {
    Wireless_DebugPrintf(data_02135758, data_02135670[gWhSysState]);
    gWhSysState = s;
    Wireless_DebugPrintf(data_02135760, data_02135670[gWhSysState]);
}

/* Disconnects the client from the host and waits for completion; returns 1 on success or if already disconnected. */
s32 WH_StateInEndChild(void) {
    s32 result;
    s32 retries;

    Wireless_DebugPrintf(data_021363d4, data_02134e94, gWhSysState);
    gWhStep       = 10;
    data_0213fcd4 = 0;
    result        = WM_Disconnect(WH_StateOutEndChild, 0);
    if (result == 0) {
        ChangeState(3);
        return 1;
    }
    if (result != 2) {
        if (gWhSysState == 8) {
            Wireless_DebugPrintf(data_021363bc);
            ChangeState(3);
            return 1;
        }
        Wireless_DebugPrintf(data_021363a8, data_02134e94,
                             (result >= 0 && result < sizeof(data_02135698) / sizeof(data_02135698[0])) ? data_02135698[result]
                                                                                                        : data_02134d30);
        if (gWhSysState != 9) {
            data_0213fcd4 = result;
        }
        return 0;
    }
    Wireless_DebugPrintf(data_0213638c);
    ChangeState(3);
    retries = gWhTimeout;
    while (gWhStep != 11 && data_0213fcd4 == 0 && retries > 0) {
        OS_SpinWait(0x101d0);
        gWhStep;
        retries--;
    }
    return data_0213fcd4 == 0;
}
