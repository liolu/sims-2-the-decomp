/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_02134d30[];
extern u8 data_021350c4[];
extern u8 data_021355b0[];
extern u8 data_02135670[];
extern u8 data_02135698[];
extern u8 data_02135758[];
extern u8 data_02135760[];
extern u8 data_02135d8c[];
extern u8 data_02135dac[];
extern u8 data_02135dc0[];
extern u8 data_02135dd4[];
extern u8 data_02135df0[];
extern u8 data_02135e0c[];
extern u8 data_02135e20[];
extern u8 data_02135e38[];
extern s32 gWhStep;
extern s32 gWhSysState;
extern s32 data_0213fcd4;
void WH_StateOutEndParentMP();
void Wireless_DebugPrintf();
void WH_SetError();
void WH_ChangeSysState();
s32 WH_GetSystemState();
s32 WH_StateInEndParent();
void Wireless_WaitForStep();
s32 WH_GetWMErrCodeName();
s32 WM_EndMP();

/* Callback for the end of host key sharing: then stops the exchanges and the host. */
void WH_StateOutEndParentKeyShare(u8 *msg) {
    s32 ok;
    s32 result;
    u16 errCode;
    void **errTable;
    void **errName;
    s32 errCopy;
    s32 g;
    enum {
        N9 = 9
    } nine;

    Wireless_DebugPrintf(data_02135dc0, data_021355b0, gWhSysState);
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0) {
        if ((s32) errCode >= 0 && (u32) errCode < 0x17U) {
            errTable = (void **) data_02135698;
            errName  = (void **) errTable[errCode];
        } else {
            errName = (void **) data_02134d30;
        }
        Wireless_DebugPrintf(data_02135dac, data_021355b0, errName);
        errCopy = *(u16 *) (msg + 2);
        if (gWhSysState != 9) {
            data_0213fcd4 = errCopy;
        }
        Wireless_DebugPrintf(data_02135758, ((void **) data_02135670)[gWhSysState]);
        nine        = N9;
        gWhSysState = nine;
        Wireless_DebugPrintf(data_02135760, ((void **) data_02135670)[nine]);
        return;
    }
    Wireless_DebugPrintf(data_02135e38, data_021350c4, WH_GetSystemState());
    gWhStep       = 0x14;
    data_0213fcd4 = 0;
    WH_ChangeSysState(3);
    result = WM_EndMP(WH_StateOutEndParentMP);
    if (result == 0) {
        ok = WH_StateInEndParent();
    } else if (result != 2) {
        Wireless_DebugPrintf(data_02135e20);
        Wireless_DebugPrintf(data_02135e0c, data_021350c4, WH_GetWMErrCodeName(result));
        WH_SetError(result);
        ok = 0;
    } else {
        Wireless_WaitForStep(0x15);
        if (data_0213fcd4 == 0) {
            Wireless_DebugPrintf(data_02135df0);
            ok = WH_StateInEndParent();
        } else {
            Wireless_DebugPrintf(data_02135dd4);
            ok = 0;
        }
    }
    if (ok != 0) {
        gWhStep = 0x13;
        return;
    }
    Wireless_DebugPrintf(data_02135d8c);
    Wireless_DebugPrintf(data_02135758, ((void **) data_02135670)[gWhSysState]);
    nine        = N9;
    gWhSysState = nine;
    Wireless_DebugPrintf(data_02135760, ((void **) data_02135670)[nine]);
}
