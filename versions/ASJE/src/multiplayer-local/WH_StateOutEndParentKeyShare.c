/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_02135104[];
extern u8 data_02135498[];
extern u8 data_02135984[];
extern u8 data_02135a44[];
extern u8 data_02135a6c[];
extern u8 data_02135b2c[];
extern u8 data_02135b34[];
extern u8 data_02136160[];
extern u8 data_02136180[];
extern u8 data_02136194[];
extern u8 data_021361a8[];
extern u8 data_021361c4[];
extern u8 data_021361e0[];
extern u8 data_021361f4[];
extern u8 data_0213620c[];
extern s32 gWhStep;
extern s32 gWhSysState;
extern s32 data_0214006c;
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

    Wireless_DebugPrintf(data_02136194, data_02135984, gWhSysState);
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0) {
        if ((s32) errCode >= 0 && (u32) errCode < 0x17U) {
            errTable = (void **) data_02135a6c;
            errName  = (void **) errTable[errCode];
        } else {
            errName = (void **) data_02135104;
        }
        Wireless_DebugPrintf(data_02136180, data_02135984, errName);
        errCopy = *(u16 *) (msg + 2);
        if (gWhSysState != 9) {
            data_0214006c = errCopy;
        }
        Wireless_DebugPrintf(data_02135b2c, ((void **) data_02135a44)[gWhSysState]);
        nine        = N9;
        gWhSysState = nine;
        Wireless_DebugPrintf(data_02135b34, ((void **) data_02135a44)[nine]);
        return;
    }
    Wireless_DebugPrintf(data_0213620c, data_02135498, WH_GetSystemState());
    gWhStep       = 0x14;
    data_0214006c = 0;
    WH_ChangeSysState(3);
    result = WM_EndMP(WH_StateOutEndParentMP);
    if (result == 0) {
        ok = WH_StateInEndParent();
    } else if (result != 2) {
        Wireless_DebugPrintf(data_021361f4);
        Wireless_DebugPrintf(data_021361e0, data_02135498, WH_GetWMErrCodeName(result));
        WH_SetError(result);
        ok = 0;
    } else {
        Wireless_WaitForStep(0x15);
        if (data_0214006c == 0) {
            Wireless_DebugPrintf(data_021361c4);
            ok = WH_StateInEndParent();
        } else {
            Wireless_DebugPrintf(data_021361a8);
            ok = 0;
        }
    }
    if (ok != 0) {
        gWhStep = 0x13;
        return;
    }
    Wireless_DebugPrintf(data_02136160);
    Wireless_DebugPrintf(data_02135b2c, ((void **) data_02135a44)[gWhSysState]);
    nine        = N9;
    gWhSysState = nine;
    Wireless_DebugPrintf(data_02135b34, ((void **) data_02135a44)[nine]);
}
