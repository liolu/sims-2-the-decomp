/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Wireless_DebugPrintf();
s32 WM_StartDataSharing();
s32 WM_StartKeySharing();

extern u8 WH_StateOutStartParentKeyShare;
extern u8 data_02135104;
extern u8 data_021357a4;
extern u8 data_02135a04;
extern u8 data_02135a44;
extern u8 data_02135a6c;
extern u8 data_02135b2c;
extern u8 data_02135b34;
extern u8 data_02136088;
extern u8 data_021360a8;
extern u8 data_021360c0;
extern u8 data_021360d4;
extern u8 data_021360e8;
extern u8 data_021360fc;
extern u8 data_02140020;
extern u8 data_02140100;
extern u8 data_02140460;
extern s32 gWhStep;
extern s32 gWhSysState;
extern s32 data_02140068;
extern s32 data_0214006c;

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
            errName = ((u8 **) &data_02135a6c)[errCode];
        } else {
            errName = &data_02135104;
        }
        Wireless_DebugPrintf(&data_021360d4, &data_021357a4, errName);
        errCopy = *(u16 *) (msg + 2);
        if (gWhSysState != 9) {
            data_0214006c = errCopy;
        }
        Wireless_DebugPrintf(&data_02135b2c, ((u8 **) &data_02135a44)[gWhSysState]);
        f9          = 9;
        gWhSysState = f9;
        Wireless_DebugPrintf(&data_02135b34, ((u8 **) &data_02135a44)[f9]);
        return;
    }
    msgState    = *(u16 *) (msg + 4);
    stateOffset = msgState - 0xA;
    switch (stateOffset) {
        case 0:
            if (data_02140068 == 2) {
                sysState = gWhSysState;
                if (sysState == 4) {
                    Wireless_DebugPrintf(&data_021360fc, &data_02135a04, sysState);
                    gWhStep = 0x2a;
                    Wireless_DebugPrintf(&data_02135b2c, ((u8 **) &data_02135a44)[gWhSysState]);
                    f6          = 6;
                    gWhSysState = f6;
                    Wireless_DebugPrintf(&data_02135b34, ((u8 **) &data_02135a44)[f6]);
                    result = WM_StartKeySharing(&WH_StateOutStartParentKeyShare, &data_02140100);
                    if (result != 2) {
                        if ((result >= 0) && ((u32) result < 0x17)) {
                            errName = ((u8 **) &data_02135a6c)[result];
                        } else {
                            errName = &data_02135104;
                        }
                        Wireless_DebugPrintf(&data_021360e8, &data_02135a04, errName);
                        if (gWhSysState != 9) {
                            data_0214006c = result;
                        }
                        Wireless_DebugPrintf(&data_02135b2c, ((u8 **) &data_02135a44)[gWhSysState]);
                        f9          = 9;
                        gWhSysState = f9;
                        Wireless_DebugPrintf(&data_02135b34, ((u8 **) &data_02135a44)[f9]);
                        ok = 0;
                    } else {
                        ok = 1;
                    }
                    if (ok != 0) {
                        return;
                    }
                    Wireless_DebugPrintf(&data_02135b2c, ((u8 **) &data_02135a44)[gWhSysState]);
                    f9          = 9;
                    gWhSysState = f9;
                    Wireless_DebugPrintf(&data_02135b34, ((u8 **) &data_02135a44)[f9]);
                    return;
                }
                if (sysState == 6) {
                    return;
                }
                break;
            }
            if (data_02140068 == 4) {
                result = WM_StartDataSharing(&data_02140460, 0xD, 0xF, 0x7C, data_02140020);
                if (result != 0) {
                    if ((result >= 0) && ((u32) result < 0x17)) {
                        errName = ((u8 **) &data_02135a6c)[result];
                    } else {
                        errName = &data_02135104;
                    }
                    Wireless_DebugPrintf(&data_021360c0, &data_021357a4, errName);
                    if (gWhSysState != 9) {
                        data_0214006c = result;
                    }
                    Wireless_DebugPrintf(&data_02135b2c, ((u8 **) &data_02135a44)[gWhSysState]);
                    f9          = 9;
                    gWhSysState = f9;
                    Wireless_DebugPrintf(&data_02135b34, ((u8 **) &data_02135a44)[f9]);
                    return;
                }
                Wireless_DebugPrintf(&data_021360a8);
                Wireless_DebugPrintf(&data_02135b2c, ((u8 **) &data_02135a44)[gWhSysState]);
                f5          = 5;
                gWhSysState = f5;
                Wireless_DebugPrintf(&data_02135b34, ((u8 **) &data_02135a44)[f5]);
                break;
            }
            Wireless_DebugPrintf(&data_02135b2c, ((u8 **) &data_02135a44)[gWhSysState]);
            f4          = 4;
            gWhSysState = f4;
            Wireless_DebugPrintf(&data_02135b34, ((u8 **) &data_02135a44)[f4]);
            break;
        default:
            Wireless_DebugPrintf(&data_02136088, msgState);
        case 1:
        case 2:
        case 3:
            break;
    }
    gWhStep = 0x2d;
}
