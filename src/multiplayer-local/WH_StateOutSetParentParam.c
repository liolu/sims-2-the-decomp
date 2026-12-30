/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Wireless_DebugPrintf(void *, void *, s32);
s32 WM_StartParent(void *);
void WH_StateOutStartParent(void);
extern s32 gWhSysState;
extern s32 data_021401ac;
extern s32 gWhStep;
extern s32 data_02135b84[];
extern s32 data_02135bac[];
extern u8 data_021360f0;
extern u8 data_02135900;
extern u8 data_02135c6c;
extern u8 data_02135c74;
extern u8 data_02135244;
extern u8 data_021360dc;
extern u8 data_02136118;
extern u8 data_02135530;
extern u8 data_02136104;
extern u16 data_0214016c;
extern u16 data_0214017c;

/* Callback after the host parameters are set: starts the host, which becomes player 0. */
void WH_StateOutSetParentParam(void *msg) {
    s32 errCode;
    s32 errName;
    s32 ok;
    s32 errCopy;
    s32 result;
    enum {
        NINE = 9
    } nine;

    Wireless_DebugPrintf(&data_021360f0, &data_02135900, gWhSysState);
    if (*(u16 *) ((u8 *) msg + 2) != 0) {
        Wireless_DebugPrintf(&data_02135c6c, (void *) data_02135b84[gWhSysState], gWhSysState);
        nine        = NINE;
        gWhSysState = nine;
        Wireless_DebugPrintf(&data_02135c74, (void *) data_02135b84[nine], (s32) &gWhSysState);
        errCode = *(u16 *) ((u8 *) msg + 2);
        if (errCode >= 0 && (u32) errCode < 0x17) {
            errName = data_02135bac[errCode];
        } else {
            errName = (s32) &data_02135244;
        }
        Wireless_DebugPrintf(&data_021360dc, &data_02135900, errName);
        errCopy = *(u16 *) ((u8 *) msg + 2);
        if (gWhSysState != 9) {
            data_021401ac = errCopy;
        }
        return;
    }
    Wireless_DebugPrintf(&data_02136118, &data_02135530, gWhSysState);
    gWhStep = 0x28;
    if ((u32) (gWhSysState - 4) <= 2) {
        ok = 1;
    } else {
        result = WM_StartParent((void *) WH_StateOutStartParent);
        if (result != 2) {
            if (result >= 0 && (u32) result < 0x17) {
                errName = data_02135bac[result];
            } else {
                errName = (s32) &data_02135244;
            }
            Wireless_DebugPrintf(&data_02136104, &data_02135530, errName);
            if (gWhSysState != 9) {
                data_021401ac = result;
            }
            ok = 0;
        } else {
            data_0214016c = 0;
            data_0214017c = 1;
            ok            = 1;
        }
    }
    if (ok == 0) {
        Wireless_DebugPrintf(&data_02135c6c, (void *) data_02135b84[gWhSysState], gWhSysState);
        nine        = NINE;
        gWhSysState = nine;
        Wireless_DebugPrintf(&data_02135c74, (void *) data_02135b84[nine], (s32) &gWhSysState);
    }
    gWhStep = 0x21;
}
