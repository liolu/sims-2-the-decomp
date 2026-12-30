/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Wireless_DebugPrintf();
M2C_UNK MI_CpuCopy8();
M2C_UNK DC_FlushRange();
M2C_UNK OS_SpinWait();
M2C_UNK WM_StartConnectEx();
M2C_UNK WH_StateOutStartChild();
extern s32 gWhSysState;
extern s32 data_02135670[];
extern s32 data_0213fcd0;
extern u8 data_0213fc88;
extern u8 data_02135758;
extern u8 data_02135760;
extern u8 data_0213fe00;
extern u8 data_0213606c;
extern u8 data_02134fd4;
extern s32 gWhStep;
extern s32 data_0213fcd4;
extern u8 data_02136040;
extern s32 data_02135698[];
extern u8 data_02134d30;
extern u8 data_0213602c;
extern s32 gWhTimeout;
extern u8 data_02136014;
extern u8 data_02136000;
extern u8 data_02135764;

typedef enum {
    THREE = 3
} THREE_E;

/* Connects as client to the host described by hostDesc, in mode mode (1, 3 or 5), and waits for the result;
 * returns 1 on success. */
s32 WH_ChildConnect(s32 mode, void *hostDesc, s32 arg2) {
    s32 oldState;
    s32 tmp;
    s32 stateDelta;
    s32 errName;
    s32 res;
    s32 ok;
    THREE_E newState;

    oldState      = gWhSysState;
    data_0213fcd0 = mode;
    data_0213fc88 = arg2;
    Wireless_DebugPrintf(&data_02135758, data_02135670[oldState], arg2);
    newState    = THREE;
    gWhSysState = newState;
    Wireless_DebugPrintf(&data_02135760, data_02135670[newState], &gWhSysState);
    if (mode == 1 || mode == 3 || mode == 5) {
        MI_CpuCopy8(hostDesc, &data_0213fe00, 0xC0);
        DC_FlushRange(&data_0213fe00, 0xC0);
        Wireless_DebugPrintf(&data_0213606c, &data_02134fd4, gWhSysState);
        tmp           = 0x22;
        stateDelta    = gWhSysState - 4;
        gWhStep       = tmp;
        errName       = 0;
        data_0213fcd4 = errName;
        if ((u32) stateDelta <= 2) {
            Wireless_DebugPrintf(&data_02136040);
            res = 1;
        } else {
            tmp = WM_StartConnectEx(WH_StateOutStartChild, &data_0213fe00, errName, 1, errName);
            if (tmp == 0) {
                res = 1;
            } else if (tmp != 2) {
                if (tmp >= 0 && (u32) tmp < 0x17) {
                    errName = data_02135698[tmp];
                } else {
                    errName = (s32) &data_02134d30;
                }
                Wireless_DebugPrintf(&data_0213602c, &data_02134fd4, errName);
                if (gWhSysState != 9) {
                    data_0213fcd4 = tmp;
                }
                res = 0;
            } else {
                tmp = gWhTimeout;
                while (gWhStep != 0x23 && data_0213fcd4 == 0 && tmp > 0) {
                    OS_SpinWait(0x101D0);
                    (void) *(volatile s32 *) &gWhStep;
                    tmp -= 1;
                }
                if (data_0213fcd4 != 0 || tmp == 0) {
                    ok = 0;
                } else {
                    ok = 1;
                }
                if (ok) {
                    Wireless_DebugPrintf(&data_02136014);
                    res = 1;
                } else {
                    Wireless_DebugPrintf(&data_02136000);
                    res = 0;
                }
            }
        }
        return res != 0;
    }
    Wireless_DebugPrintf(&data_02135764, mode);
    return 1;
}
