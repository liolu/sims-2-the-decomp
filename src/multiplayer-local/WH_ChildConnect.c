/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Wireless_DebugPrintf();
M2C_UNK MI_CpuCopy8();
M2C_UNK DC_FlushRange();
M2C_UNK OS_SpinWait();
M2C_UNK WM_StartConnectEx();
M2C_UNK WH_StateOutStartChild();
extern s32 gWhSysState;
extern s32 data_02135b84[];
extern s32 data_021401a8;
extern u8 data_02140160;
extern u8 data_02135c6c;
extern u8 data_02135c74;
extern u8 data_021402e0;
extern u8 data_02136580;
extern u8 data_021354e8;
extern s32 gWhStep;
extern s32 data_021401ac;
extern u8 data_02136554;
extern s32 data_02135bac[];
extern u8 data_02135244;
extern u8 data_02136540;
extern s32 gWhTimeout;
extern u8 data_02136528;
extern u8 data_02136514;
extern u8 data_02135c78;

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
    data_021401a8 = mode;
    data_02140160 = arg2;
    Wireless_DebugPrintf(&data_02135c6c, data_02135b84[oldState], arg2);
    newState    = THREE;
    gWhSysState = newState;
    Wireless_DebugPrintf(&data_02135c74, data_02135b84[newState], &gWhSysState);
    if (mode == 1 || mode == 3 || mode == 5) {
        MI_CpuCopy8(hostDesc, &data_021402e0, 0xC0);
        DC_FlushRange(&data_021402e0, 0xC0);
        Wireless_DebugPrintf(&data_02136580, &data_021354e8, gWhSysState);
        tmp           = 0x22;
        stateDelta    = gWhSysState - 4;
        gWhStep       = tmp;
        errName       = 0;
        data_021401ac = errName;
        if ((u32) stateDelta <= 2) {
            Wireless_DebugPrintf(&data_02136554);
            res = 1;
        } else {
            tmp = WM_StartConnectEx(WH_StateOutStartChild, &data_021402e0, errName, 1, errName);
            if (tmp == 0) {
                res = 1;
            } else if (tmp != 2) {
                if (tmp >= 0 && (u32) tmp < 0x17) {
                    errName = data_02135bac[tmp];
                } else {
                    errName = (s32) &data_02135244;
                }
                Wireless_DebugPrintf(&data_02136540, &data_021354e8, errName);
                if (gWhSysState != 9) {
                    data_021401ac = tmp;
                }
                res = 0;
            } else {
                tmp = gWhTimeout;
                while (gWhStep != 0x23 && data_021401ac == 0 && tmp > 0) {
                    OS_SpinWait(0x101D0);
                    (void) *(volatile s32 *) &gWhStep;
                    tmp -= 1;
                }
                if (data_021401ac != 0 || tmp == 0) {
                    ok = 0;
                } else {
                    ok = 1;
                }
                if (ok) {
                    Wireless_DebugPrintf(&data_02136528);
                    res = 1;
                } else {
                    Wireless_DebugPrintf(&data_02136514);
                    res = 0;
                }
            }
        }
        return res != 0;
    }
    Wireless_DebugPrintf(&data_02135c78, mode);
    return 1;
}
