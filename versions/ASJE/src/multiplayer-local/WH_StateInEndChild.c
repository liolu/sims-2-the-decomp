/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

void Wireless_DebugPrintf(const char *fmt, ...);
s32 WM_Disconnect(void (*cb)(void *), u32 a);
void OS_SpinWait(s32);
void WH_StateOutEndChild(void *);

extern s32 gWhSysState;
extern volatile s32 gWhStep;
extern s32 data_0214006c;
extern s32 gWhTimeout;
extern char data_021367a8[];
extern char data_02135268[];
extern char *data_02135a44[];
extern char data_02135b2c[];
extern char data_02135b34[];
extern char data_02136790[];
extern char *data_02135a6c[23];
extern char data_02135104[];
extern char data_0213677c[];
extern char data_02136760[];

static inline void ChangeState(s32 s) {
    Wireless_DebugPrintf(data_02135b2c, data_02135a44[gWhSysState]);
    gWhSysState = s;
    Wireless_DebugPrintf(data_02135b34, data_02135a44[gWhSysState]);
}

/* Disconnects the client from the host and waits for completion; returns 1 on success or if already disconnected. */
s32 WH_StateInEndChild(void) {
    s32 result;
    s32 retries;

    Wireless_DebugPrintf(data_021367a8, data_02135268, gWhSysState);
    gWhStep       = 10;
    data_0214006c = 0;
    result        = WM_Disconnect(WH_StateOutEndChild, 0);
    if (result == 0) {
        ChangeState(3);
        return 1;
    }
    if (result != 2) {
        if (gWhSysState == 8) {
            Wireless_DebugPrintf(data_02136790);
            ChangeState(3);
            return 1;
        }
        Wireless_DebugPrintf(data_0213677c, data_02135268,
                             (result >= 0 && result < sizeof(data_02135a6c) / sizeof(data_02135a6c[0])) ? data_02135a6c[result]
                                                                                                        : data_02135104);
        if (gWhSysState != 9) {
            data_0214006c = result;
        }
        return 0;
    }
    Wireless_DebugPrintf(data_02136760);
    ChangeState(3);
    retries = gWhTimeout;
    while (gWhStep != 11 && data_0214006c == 0 && retries > 0) {
        OS_SpinWait(0x101d0);
        gWhStep;
        retries--;
    }
    return data_0214006c == 0;
}
