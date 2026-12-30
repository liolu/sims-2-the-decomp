/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u32 gWhSysState;
extern u8 data_02135e88[];
extern u8 data_02134f34[];
extern u32 data_0213fcd4;
extern u32 gWhStep;
extern u32 gWhTimeout;
extern u32 data_02135698[];
extern u8 data_02134d30[];
extern u8 data_02135e74[];

M2C_UNK Wireless_DebugPrintf();
M2C_UNK WM_EndParent();
M2C_UNK OS_SpinWait();
M2C_UNK WH_StateOutEndParent();

/* Stops the wireless host and waits for completion; returns 1 on success. */
s32 WH_StateInEndParent(void) {
    s32 result;
    s32 retries;
    u32 errName;

    Wireless_DebugPrintf(data_02135e88, data_02134f34, gWhSysState);
    data_0213fcd4 = 0;
    gWhStep       = 0x10;
    result        = WM_EndParent(WH_StateOutEndParent);
    if (result == 0) {
        return 1;
    }
    if (result != 2) {
        if (result >= 0 && (u32) result < 0x17) {
            errName = data_02135698[result];
        } else {
            errName = (u32) data_02134d30;
        }
        Wireless_DebugPrintf(data_02135e74, data_02134f34, errName);
        if (gWhSysState != 9) {
            data_0213fcd4 = result;
        }
        return 0;
    }
    retries = gWhTimeout;
    while (gWhStep != 0x11 && data_0213fcd4 == 0 && retries > 0) {
        OS_SpinWait(0x101d0);
        (void) *(volatile u32 *) &gWhStep;
        retries--;
    }
    return data_0213fcd4 == 0;
}
