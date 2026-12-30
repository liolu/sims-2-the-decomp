/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Wireless_DebugPrintf();
s32 WM_StartDataSharing();
s32 WM_StartKeySharing();

extern u8 WH_StateOutStartChildKeyShare;
extern u8 data_02136774;
extern u8 data_021357a0;
extern u8 data_02136760;
extern u8 data_02135244;
extern u8 data_02135bac;
extern u8 data_021366d0;
extern u8 data_0213679c;
extern u8 data_02135aa4;
extern u8 data_02135c6c;
extern u8 data_02135b84;
extern u8 data_02135c74;
extern u8 data_02136788;
extern u8 data_02136738;
extern u8 data_021366f0;
extern u8 data_02136724;
extern u8 data_021405a0;
extern u8 data_02140240;
extern u8 data_02140160;
extern s32 gWhStep;
extern s32 gWhSysState;
extern s32 data_021401a8;
extern s32 data_021401ac;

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

    Wireless_DebugPrintf(&data_02136774, &data_021357a0, gWhSysState);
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
            errName = ((u8 **) &data_02135bac)[errCode];
        } else {
            errName = &data_02135244;
        }
        Wireless_DebugPrintf(&data_02136760, &data_021357a0, errName);
        errCopy = *(u16 *) (msg + 2);
        if (gWhSysState != 9) {
            data_021401ac = errCopy;
        }
        return;
    }
    msgState    = *(u16 *) (msg + 4);
    stateOffset = msgState - 0xA;
    switch (stateOffset) {
        case 0:
            if (data_021401a8 == 3) {
                sysState = gWhSysState;
                if (sysState == 6) {
                    return;
                }
                if (sysState == 4) {
                    Wireless_DebugPrintf(&data_0213679c, &data_02135aa4, sysState);
                    gWhStep = 0x26;
                    if (gWhSysState == 6) {
                        ok = 1;
                    } else if (gWhSysState != 4) {
                        ok = 0;
                    } else {
                        Wireless_DebugPrintf(&data_02135c6c, ((u8 **) &data_02135b84)[gWhSysState]);
                        f6          = 6;
                        gWhSysState = f6;
                        Wireless_DebugPrintf(&data_02135c74, ((u8 **) &data_02135b84)[f6]);
                        result = WM_StartKeySharing(&WH_StateOutStartChildKeyShare, &data_02140240);
                        if (result != 2) {
                            if ((result >= 0) && ((u32) result < 0x17)) {
                                errName = ((u8 **) &data_02135bac)[result];
                            } else {
                                errName = &data_02135244;
                            }
                            Wireless_DebugPrintf(&data_02136788, &data_02135aa4, errName);
                            if (gWhSysState != 9) {
                                data_021401ac = result;
                            }
                            ok = 0;
                        } else {
                            ok = 1;
                        }
                    }
                    if (ok != 0) {
                        return;
                    }
                    Wireless_DebugPrintf(&data_02136738);
                    return;
                }
                goto set4;
            }
            if (data_021401a8 == 5) {
                result = WM_StartDataSharing(&data_021405a0, 0xD, 0xF, 0x7C, (s32) data_02140160);
                if (result != 0) {
                    if ((result >= 0) && ((u32) result < 0x17)) {
                        errName = ((u8 **) &data_02135bac)[result];
                    } else {
                        errName = &data_02135244;
                    }
                    Wireless_DebugPrintf(&data_02136724, &data_021357a0, errName);
                    if (gWhSysState != 9) {
                        data_021401ac = result;
                    }
                    return;
                }
                Wireless_DebugPrintf(&data_021366f0);
                Wireless_DebugPrintf(&data_02135c6c, ((u8 **) &data_02135b84)[gWhSysState]);
                f5          = 5;
                gWhSysState = f5;
                Wireless_DebugPrintf(&data_02135c74, ((u8 **) &data_02135b84)[f5]);
                return;
            }
        set4:
            Wireless_DebugPrintf(&data_02135c6c, ((u8 **) &data_02135b84)[gWhSysState]);
            f4          = 4;
            gWhSysState = f4;
            Wireless_DebugPrintf(&data_02135c74, ((u8 **) &data_02135b84)[f4]);
            return;
        default:
        case 1:
            Wireless_DebugPrintf(&data_021366d0, msgState);
        case 2:
        case 3:
            return;
    }
}
