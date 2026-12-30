/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_02135244[];
extern u8 data_021355d8[];
extern u8 data_02135ac4[];
extern u8 data_02135b84[];
extern u8 data_02135bac[];
extern u8 data_02135c6c[];
extern u8 data_02135c74[];
extern u8 data_021362a0[];
extern u8 data_021362c0[];
extern u8 data_021362d4[];
extern u8 data_021362e8[];
extern u8 data_02136304[];
extern u8 data_02136320[];
extern u8 data_02136334[];
extern u8 data_0213634c[];
extern s32 gWhStep;
extern s32 gWhSysState;
extern s32 data_021401ac;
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

    Wireless_DebugPrintf(data_021362d4, data_02135ac4, gWhSysState);
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0) {
        if ((s32) errCode >= 0 && (u32) errCode < 0x17U) {
            errTable = (void **) data_02135bac;
            errName  = (void **) errTable[errCode];
        } else {
            errName = (void **) data_02135244;
        }
        Wireless_DebugPrintf(data_021362c0, data_02135ac4, errName);
        errCopy = *(u16 *) (msg + 2);
        if (gWhSysState != 9) {
            data_021401ac = errCopy;
        }
        Wireless_DebugPrintf(data_02135c6c, ((void **) data_02135b84)[gWhSysState]);
        nine        = N9;
        gWhSysState = nine;
        Wireless_DebugPrintf(data_02135c74, ((void **) data_02135b84)[nine]);
        return;
    }
    Wireless_DebugPrintf(data_0213634c, data_021355d8, WH_GetSystemState());
    gWhStep       = 0x14;
    data_021401ac = 0;
    WH_ChangeSysState(3);
    result = WM_EndMP(WH_StateOutEndParentMP);
    if (result == 0) {
        ok = WH_StateInEndParent();
    } else if (result != 2) {
        Wireless_DebugPrintf(data_02136334);
        Wireless_DebugPrintf(data_02136320, data_021355d8, WH_GetWMErrCodeName(result));
        WH_SetError(result);
        ok = 0;
    } else {
        Wireless_WaitForStep(0x15);
        if (data_021401ac == 0) {
            Wireless_DebugPrintf(data_02136304);
            ok = WH_StateInEndParent();
        } else {
            Wireless_DebugPrintf(data_021362e8);
            ok = 0;
        }
    }
    if (ok != 0) {
        gWhStep = 0x13;
        return;
    }
    Wireless_DebugPrintf(data_021362a0);
    Wireless_DebugPrintf(data_02135c6c, ((void **) data_02135b84)[gWhSysState]);
    nine        = N9;
    gWhSysState = nine;
    Wireless_DebugPrintf(data_02135c74, ((void **) data_02135b84)[nine]);
}
