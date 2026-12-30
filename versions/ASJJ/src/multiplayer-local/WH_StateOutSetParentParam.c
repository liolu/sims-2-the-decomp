/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Wireless_DebugPrintf(void *, void *, s32);
s32 WM_StartParent(void *);
void WH_StateOutStartParent(void);
extern s32 gWhSysState;
extern s32 data_0213fcd4;
extern s32 gWhStep;
extern s32 data_02135670[];
extern s32 data_02135698[];
extern u8 data_02135bdc;
extern u8 data_021353ec;
extern u8 data_02135758;
extern u8 data_02135760;
extern u8 data_02134d30;
extern u8 data_02135bc8;
extern u8 data_02135c04;
extern u8 data_0213501c;
extern u8 data_02135bf0;
extern u16 data_0213fc94;
extern u16 data_0213fca4;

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

    Wireless_DebugPrintf(&data_02135bdc, &data_021353ec, gWhSysState);
    if (*(u16 *) ((u8 *) msg + 2) != 0) {
        Wireless_DebugPrintf(&data_02135758, (void *) data_02135670[gWhSysState], gWhSysState);
        nine        = NINE;
        gWhSysState = nine;
        Wireless_DebugPrintf(&data_02135760, (void *) data_02135670[nine], (s32) &gWhSysState);
        errCode = *(u16 *) ((u8 *) msg + 2);
        if (errCode >= 0 && (u32) errCode < 0x17) {
            errName = data_02135698[errCode];
        } else {
            errName = (s32) &data_02134d30;
        }
        Wireless_DebugPrintf(&data_02135bc8, &data_021353ec, errName);
        errCopy = *(u16 *) ((u8 *) msg + 2);
        if (gWhSysState != 9) {
            data_0213fcd4 = errCopy;
        }
        return;
    }
    Wireless_DebugPrintf(&data_02135c04, &data_0213501c, gWhSysState);
    gWhStep = 0x28;
    if ((u32) (gWhSysState - 4) <= 2) {
        ok = 1;
    } else {
        result = WM_StartParent((void *) WH_StateOutStartParent);
        if (result != 2) {
            if (result >= 0 && (u32) result < 0x17) {
                errName = data_02135698[result];
            } else {
                errName = (s32) &data_02134d30;
            }
            Wireless_DebugPrintf(&data_02135bf0, &data_0213501c, errName);
            if (gWhSysState != 9) {
                data_0213fcd4 = result;
            }
            ok = 0;
        } else {
            data_0213fc94 = 0;
            data_0213fca4 = 1;
            ok            = 1;
        }
    }
    if (ok == 0) {
        Wireless_DebugPrintf(&data_02135758, (void *) data_02135670[gWhSysState], gWhSysState);
        nine        = NINE;
        gWhSysState = nine;
        Wireless_DebugPrintf(&data_02135760, (void *) data_02135670[nine], (s32) &gWhSysState);
    }
    gWhStep = 0x21;
}
