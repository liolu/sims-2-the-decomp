/* compiler: 1.2/sp2p3 */
#include "m2c.h"
/* unprototyped callees: the asm leaves r1/r2 stale for 1-arg and 2-arg calls */
void Wireless_DebugPrintf();
void WH_SetError();
void WH_ChangeSysState();
s32 WH_GetSystemState();
s32 WH_GetWMErrCodeName();
s32 WM_GetAllowedChannel();
s32 WHi_MeasureChannel();
void WH_StateOutMeasureChannel(void *);

extern u8 data_02134d30;
extern u8 data_0213513c;
extern u8 data_0213530c;
extern s32 data_02135670[];
extern s32 data_02135698[];
extern u8 data_02135758;
extern u8 data_02135760;
extern u8 data_02135794;
extern u8 data_02136438;
extern u8 data_0213645c;
extern u8 data_0213647c;
extern u8 data_021364ac;
extern u8 data_021364c0;
extern u8 data_021364f8;
extern u8 data_0213650c;
extern u16 data_0213fc90;
extern u16 data_0213fca0;
extern s32 gWhStep;
extern s32 gWhSysState;
extern s32 data_0213fcd4;

/* Starts measuring the load of the allowed channels, to pick the least busy one before hosting; returns 0 on
 * error. */
s32 WH_StartMeasureChannel(void) {
    s32 e;
    s32 v2;
    s32 r;
    u16 res;
    enum {
        THREE = 3
    } three;
    enum {
        NINE = 9
    } nine;

    data_0213fc90 = 0;
    data_0213fca0 = 0x65;
    Wireless_DebugPrintf(&data_02135758, data_02135670[gWhSysState]);
    three       = THREE;
    gWhSysState = three;
    Wireless_DebugPrintf(&data_02135760, data_02135670[three]);
    res = 1;
    Wireless_DebugPrintf(&data_0213650c, &data_0213530c, WH_GetSystemState());
    gWhStep = 0x18;
    r       = WM_GetAllowedChannel();
    if (r == 0x8000) {
        Wireless_DebugPrintf(&data_021364f8, &data_0213530c, WH_GetWMErrCodeName(3));
        WH_SetError(3);
        Wireless_DebugPrintf(&data_021364c0);
        WH_ChangeSysState(9);
        res = 3;
    } else if (r == 0) {
        Wireless_DebugPrintf(&data_021364ac, &data_0213530c, WH_GetWMErrCodeName(0x16));
        WH_SetError(0x16);
        Wireless_DebugPrintf(&data_0213647c);
        WH_ChangeSysState(9);
        res = 0x18;
    } else {
        while (!((1 << (res - 1)) & r)) {
            res = res + 1;
            if ((u32) res > 0x10U) {
                res = 0x18;
                goto join;
            }
        }
        r = WHi_MeasureChannel(WH_StateOutMeasureChannel, res);
        if (r != 2) {
            Wireless_DebugPrintf(&data_0213645c, r);
            res = (u16) r;
        } else {
            Wireless_DebugPrintf(&data_02136438);
            res = (u16) r;
        }
    }
join:
    if (res == 0x18) {
        e = 0x18;
        if (e >= 0 && (u32) e < 0x17U) {
            v2 = data_02135698[e];
        } else {
            v2 = (s32) &data_02134d30;
        }
        Wireless_DebugPrintf(&data_02135794, &data_0213513c, v2);
        if (gWhSysState != 9) {
            data_0213fcd4 = e;
        }
        Wireless_DebugPrintf(&data_02135758, data_02135670[gWhSysState]);
        nine        = NINE;
        gWhSysState = nine;
        Wireless_DebugPrintf(&data_02135760, data_02135670[nine]);
        return 0;
    }
    if (res != 2) {
        if ((s32) res >= 0 && res < 0x17U) {
            v2 = data_02135698[res];
        } else {
            v2 = (s32) &data_02134d30;
        }
        Wireless_DebugPrintf(&data_02135794, &data_0213513c, v2);
        if (gWhSysState != 9) {
            data_0213fcd4 = (s32) res;
        }
        Wireless_DebugPrintf(&data_02135758, data_02135670[gWhSysState]);
        nine        = NINE;
        gWhSysState = nine;
        Wireless_DebugPrintf(&data_02135760, data_02135670[nine]);
        return 0;
    }
    return 1;
}
