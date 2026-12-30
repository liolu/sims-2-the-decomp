/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Wireless_DebugPrintf(void *, void *, s32);
s32 WM_StartParent(void *);
void WH_StateOutStartParent(void);
extern s32 gWhSysState;
extern s32 data_0214006c;
extern s32 gWhStep;
extern s32 data_02135a44[];
extern s32 data_02135a6c[];
extern u8 data_02135fb0;
extern u8 data_021357c0;
extern u8 data_02135b2c;
extern u8 data_02135b34;
extern u8 data_02135104;
extern u8 data_02135f9c;
extern u8 data_02135fd8;
extern u8 data_021353f0;
extern u8 data_02135fc4;
extern u16 data_0214002c;
extern u16 data_0214003c;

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

    Wireless_DebugPrintf(&data_02135fb0, &data_021357c0, gWhSysState);
    if (*(u16 *) ((u8 *) msg + 2) != 0) {
        Wireless_DebugPrintf(&data_02135b2c, (void *) data_02135a44[gWhSysState], gWhSysState);
        nine        = NINE;
        gWhSysState = nine;
        Wireless_DebugPrintf(&data_02135b34, (void *) data_02135a44[nine], (s32) &gWhSysState);
        errCode = *(u16 *) ((u8 *) msg + 2);
        if (errCode >= 0 && (u32) errCode < 0x17) {
            errName = data_02135a6c[errCode];
        } else {
            errName = (s32) &data_02135104;
        }
        Wireless_DebugPrintf(&data_02135f9c, &data_021357c0, errName);
        errCopy = *(u16 *) ((u8 *) msg + 2);
        if (gWhSysState != 9) {
            data_0214006c = errCopy;
        }
        return;
    }
    Wireless_DebugPrintf(&data_02135fd8, &data_021353f0, gWhSysState);
    gWhStep = 0x28;
    if ((u32) (gWhSysState - 4) <= 2) {
        ok = 1;
    } else {
        result = WM_StartParent((void *) WH_StateOutStartParent);
        if (result != 2) {
            if (result >= 0 && (u32) result < 0x17) {
                errName = data_02135a6c[result];
            } else {
                errName = (s32) &data_02135104;
            }
            Wireless_DebugPrintf(&data_02135fc4, &data_021353f0, errName);
            if (gWhSysState != 9) {
                data_0214006c = result;
            }
            ok = 0;
        } else {
            data_0214002c = 0;
            data_0214003c = 1;
            ok            = 1;
        }
    }
    if (ok == 0) {
        Wireless_DebugPrintf(&data_02135b2c, (void *) data_02135a44[gWhSysState], gWhSysState);
        nine        = NINE;
        gWhSysState = nine;
        Wireless_DebugPrintf(&data_02135b34, (void *) data_02135a44[nine], (s32) &gWhSysState);
    }
    gWhStep = 0x21;
}
