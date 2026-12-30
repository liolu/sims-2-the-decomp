/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Wireless_DebugPrintf();
s32 WM_StartDataSharing();
s32 WM_StartKeySharing();

extern u8 WH_StateOutStartParentKeyShare;
extern u8 data_02134d30;
extern u8 data_021353d0;
extern u8 data_02135630;
extern u8 data_02135670;
extern u8 data_02135698;
extern u8 data_02135758;
extern u8 data_02135760;
extern u8 data_02135cb4;
extern u8 data_02135cd4;
extern u8 data_02135cec;
extern u8 data_02135d00;
extern u8 data_02135d14;
extern u8 data_02135d28;
extern u8 data_0213fc88;
extern u8 data_0213fd60;
extern u8 data_021400c0;
extern s32 gWhStep;
extern s32 gWhSysState;
extern s32 data_0213fcd0;
extern s32 data_0213fcd4;

/* Callback for the start of host exchanges: launches data sharing (mode 4) or key sharing (mode 2). */
void WH_StateOutStartParentMP(u8 *msg) {
    u8 *errName;
    s32 result;
    s32 stateOffset;
    s32 ok;
    u32 errCode;
    u32 msgState;
    s32 sysState;
    u32 errCopy;
    enum {
        F4 = 4
    } f4;
    enum {
        F5 = 5
    } f5;
    enum {
        F6 = 6
    } f6;
    enum {
        F9 = 9
    } f9;

    errCode = *(u16 *) (msg + 2);
    if (errCode != 0) {
        if (((s32) errCode >= 0) && (errCode < 0x17)) {
            errName = ((u8 **) &data_02135698)[errCode];
        } else {
            errName = &data_02134d30;
        }
        Wireless_DebugPrintf(&data_02135d00, &data_021353d0, errName);
        errCopy = *(u16 *) (msg + 2);
        if (gWhSysState != 9) {
            data_0213fcd4 = errCopy;
        }
        Wireless_DebugPrintf(&data_02135758, ((u8 **) &data_02135670)[gWhSysState]);
        f9          = 9;
        gWhSysState = f9;
        Wireless_DebugPrintf(&data_02135760, ((u8 **) &data_02135670)[f9]);
        return;
    }
    msgState    = *(u16 *) (msg + 4);
    stateOffset = msgState - 0xA;
    switch (stateOffset) {
        case 0:
            if (data_0213fcd0 == 2) {
                sysState = gWhSysState;
                if (sysState == 4) {
                    Wireless_DebugPrintf(&data_02135d28, &data_02135630, sysState);
                    gWhStep = 0x2a;
                    Wireless_DebugPrintf(&data_02135758, ((u8 **) &data_02135670)[gWhSysState]);
                    f6          = 6;
                    gWhSysState = f6;
                    Wireless_DebugPrintf(&data_02135760, ((u8 **) &data_02135670)[f6]);
                    result = WM_StartKeySharing(&WH_StateOutStartParentKeyShare, &data_0213fd60);
                    if (result != 2) {
                        if ((result >= 0) && ((u32) result < 0x17)) {
                            errName = ((u8 **) &data_02135698)[result];
                        } else {
                            errName = &data_02134d30;
                        }
                        Wireless_DebugPrintf(&data_02135d14, &data_02135630, errName);
                        if (gWhSysState != 9) {
                            data_0213fcd4 = result;
                        }
                        Wireless_DebugPrintf(&data_02135758, ((u8 **) &data_02135670)[gWhSysState]);
                        f9          = 9;
                        gWhSysState = f9;
                        Wireless_DebugPrintf(&data_02135760, ((u8 **) &data_02135670)[f9]);
                        ok = 0;
                    } else {
                        ok = 1;
                    }
                    if (ok != 0) {
                        return;
                    }
                    Wireless_DebugPrintf(&data_02135758, ((u8 **) &data_02135670)[gWhSysState]);
                    f9          = 9;
                    gWhSysState = f9;
                    Wireless_DebugPrintf(&data_02135760, ((u8 **) &data_02135670)[f9]);
                    return;
                }
                if (sysState == 6) {
                    return;
                }
                break;
            }
            if (data_0213fcd0 == 4) {
                result = WM_StartDataSharing(&data_021400c0, 0xD, 0xF, 0x7C, data_0213fc88);
                if (result != 0) {
                    if ((result >= 0) && ((u32) result < 0x17)) {
                        errName = ((u8 **) &data_02135698)[result];
                    } else {
                        errName = &data_02134d30;
                    }
                    Wireless_DebugPrintf(&data_02135cec, &data_021353d0, errName);
                    if (gWhSysState != 9) {
                        data_0213fcd4 = result;
                    }
                    Wireless_DebugPrintf(&data_02135758, ((u8 **) &data_02135670)[gWhSysState]);
                    f9          = 9;
                    gWhSysState = f9;
                    Wireless_DebugPrintf(&data_02135760, ((u8 **) &data_02135670)[f9]);
                    return;
                }
                Wireless_DebugPrintf(&data_02135cd4);
                Wireless_DebugPrintf(&data_02135758, ((u8 **) &data_02135670)[gWhSysState]);
                f5          = 5;
                gWhSysState = f5;
                Wireless_DebugPrintf(&data_02135760, ((u8 **) &data_02135670)[f5]);
                break;
            }
            Wireless_DebugPrintf(&data_02135758, ((u8 **) &data_02135670)[gWhSysState]);
            f4          = 4;
            gWhSysState = f4;
            Wireless_DebugPrintf(&data_02135760, ((u8 **) &data_02135670)[f4]);
            break;
        default:
            Wireless_DebugPrintf(&data_02135cb4, msgState);
        case 1:
        case 2:
        case 3:
            break;
    }
    gWhStep = 0x2d;
}
