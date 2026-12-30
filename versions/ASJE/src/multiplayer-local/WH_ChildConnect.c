/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Wireless_DebugPrintf();
M2C_UNK MI_CpuCopy8();
M2C_UNK DC_FlushRange();
M2C_UNK OS_SpinWait();
M2C_UNK WM_StartConnectEx();
M2C_UNK WH_StateOutStartChild();
extern s32 gWhSysState;
extern s32 data_02135a44[];
extern s32 data_02140068;
extern u8 data_02140020;
extern u8 data_02135b2c;
extern u8 data_02135b34;
extern u8 data_021401a0;
extern u8 data_02136440;
extern u8 data_021353a8;
extern s32 gWhStep;
extern s32 data_0214006c;
extern u8 data_02136414;
extern s32 data_02135a6c[];
extern u8 data_02135104;
extern u8 data_02136400;
extern s32 gWhTimeout;
extern u8 data_021363e8;
extern u8 data_021363d4;
extern u8 data_02135b38;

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
    data_02140068 = mode;
    data_02140020 = arg2;
    Wireless_DebugPrintf(&data_02135b2c, data_02135a44[oldState], arg2);
    newState    = THREE;
    gWhSysState = newState;
    Wireless_DebugPrintf(&data_02135b34, data_02135a44[newState], &gWhSysState);
    if (mode == 1 || mode == 3 || mode == 5) {
        MI_CpuCopy8(hostDesc, &data_021401a0, 0xC0);
        DC_FlushRange(&data_021401a0, 0xC0);
        Wireless_DebugPrintf(&data_02136440, &data_021353a8, gWhSysState);
        tmp           = 0x22;
        stateDelta    = gWhSysState - 4;
        gWhStep       = tmp;
        errName       = 0;
        data_0214006c = errName;
        if ((u32) stateDelta <= 2) {
            Wireless_DebugPrintf(&data_02136414);
            res = 1;
        } else {
            tmp = WM_StartConnectEx(WH_StateOutStartChild, &data_021401a0, errName, 1, errName);
            if (tmp == 0) {
                res = 1;
            } else if (tmp != 2) {
                if (tmp >= 0 && (u32) tmp < 0x17) {
                    errName = data_02135a6c[tmp];
                } else {
                    errName = (s32) &data_02135104;
                }
                Wireless_DebugPrintf(&data_02136400, &data_021353a8, errName);
                if (gWhSysState != 9) {
                    data_0214006c = tmp;
                }
                res = 0;
            } else {
                tmp = gWhTimeout;
                while (gWhStep != 0x23 && data_0214006c == 0 && tmp > 0) {
                    OS_SpinWait(0x101D0);
                    (void) *(volatile s32 *) &gWhStep;
                    tmp -= 1;
                }
                if (data_0214006c != 0 || tmp == 0) {
                    ok = 0;
                } else {
                    ok = 1;
                }
                if (ok) {
                    Wireless_DebugPrintf(&data_021363e8);
                    res = 1;
                } else {
                    Wireless_DebugPrintf(&data_021363d4);
                    res = 0;
                }
            }
        }
        return res != 0;
    }
    Wireless_DebugPrintf(&data_02135b38, mode);
    return 1;
}
