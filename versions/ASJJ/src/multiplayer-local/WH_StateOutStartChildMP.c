/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Wireless_DebugPrintf();
s32 WM_StartDataSharing();
s32 WM_StartKeySharing();

extern u8 WH_StateOutStartChildKeyShare;
extern u8 data_02136260;
extern u8 data_0213528c;
extern u8 data_0213624c;
extern u8 data_02134d30;
extern u8 data_02135698;
extern u8 data_021361bc;
extern u8 data_02136288;
extern u8 data_02135590;
extern u8 data_02135758;
extern u8 data_02135670;
extern u8 data_02135760;
extern u8 data_02136274;
extern u8 data_02136224;
extern u8 data_021361dc;
extern u8 data_02136210;
extern u8 data_021400c0;
extern u8 data_0213fd60;
extern u8 data_0213fc88;
extern s32 gWhStep;
extern s32 gWhSysState;
extern s32 data_0213fcd0;
extern s32 data_0213fcd4;

/* Callback for the start of client exchanges: launches data sharing (mode 5) or key sharing (mode 3). */
void WH_StateOutStartChildMP(u8 *msg) {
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

    Wireless_DebugPrintf(&data_02136260, &data_0213528c, gWhSysState);
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0) {
        if (errCode == 0xF) {
            return;
        }
        if (errCode == 9) {
            return;
        }
        if (errCode == 0xD) {
            return;
        }
        if (((s32) errCode >= 0) && (errCode < 0x17)) {
            errName = ((u8 **) &data_02135698)[errCode];
        } else {
            errName = &data_02134d30;
        }
        Wireless_DebugPrintf(&data_0213624c, &data_0213528c, errName);
        errCopy = *(u16 *) (msg + 2);
        if (gWhSysState != 9) {
            data_0213fcd4 = errCopy;
        }
        return;
    }
    msgState    = *(u16 *) (msg + 4);
    stateOffset = msgState - 0xA;
    switch (stateOffset) {
        case 0:
            if (data_0213fcd0 == 3) {
                sysState = gWhSysState;
                if (sysState == 6) {
                    return;
                }
                if (sysState == 4) {
                    Wireless_DebugPrintf(&data_02136288, &data_02135590, sysState);
                    gWhStep = 0x26;
                    if (gWhSysState == 6) {
                        ok = 1;
                    } else if (gWhSysState != 4) {
                        ok = 0;
                    } else {
                        Wireless_DebugPrintf(&data_02135758, ((u8 **) &data_02135670)[gWhSysState]);
                        f6          = 6;
                        gWhSysState = f6;
                        Wireless_DebugPrintf(&data_02135760, ((u8 **) &data_02135670)[f6]);
                        result = WM_StartKeySharing(&WH_StateOutStartChildKeyShare, &data_0213fd60);
                        if (result != 2) {
                            if ((result >= 0) && ((u32) result < 0x17)) {
                                errName = ((u8 **) &data_02135698)[result];
                            } else {
                                errName = &data_02134d30;
                            }
                            Wireless_DebugPrintf(&data_02136274, &data_02135590, errName);
                            if (gWhSysState != 9) {
                                data_0213fcd4 = result;
                            }
                            ok = 0;
                        } else {
                            ok = 1;
                        }
                    }
                    if (ok != 0) {
                        return;
                    }
                    Wireless_DebugPrintf(&data_02136224);
                    return;
                }
                goto set4;
            }
            if (data_0213fcd0 == 5) {
                result = WM_StartDataSharing(&data_021400c0, 0xD, 0xF, 0x7C, (s32) data_0213fc88);
                if (result != 0) {
                    if ((result >= 0) && ((u32) result < 0x17)) {
                        errName = ((u8 **) &data_02135698)[result];
                    } else {
                        errName = &data_02134d30;
                    }
                    Wireless_DebugPrintf(&data_02136210, &data_0213528c, errName);
                    if (gWhSysState != 9) {
                        data_0213fcd4 = result;
                    }
                    return;
                }
                Wireless_DebugPrintf(&data_021361dc);
                Wireless_DebugPrintf(&data_02135758, ((u8 **) &data_02135670)[gWhSysState]);
                f5          = 5;
                gWhSysState = f5;
                Wireless_DebugPrintf(&data_02135760, ((u8 **) &data_02135670)[f5]);
                return;
            }
        set4:
            Wireless_DebugPrintf(&data_02135758, ((u8 **) &data_02135670)[gWhSysState]);
            f4          = 4;
            gWhSysState = f4;
            Wireless_DebugPrintf(&data_02135760, ((u8 **) &data_02135670)[f4]);
            return;
        default:
        case 1:
            Wireless_DebugPrintf(&data_021361bc, msgState);
        case 2:
        case 3:
            return;
    }
}
