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

extern u8 data_02135104;
extern u8 data_021356e0;
extern u8 data_021357dc;
extern u8 data_02135a44;
extern u8 data_02135a6c;
extern u8 data_02135b2c;
extern u8 data_02135b34;
extern u8 data_0213680c;
extern u8 data_02136830;
extern u8 data_02136850;
extern u8 data_02136880;
extern u8 data_02136894;
extern u8 data_021368cc;
extern u8 data_021368e0;
extern u8 data_021368f4;
extern u8 data_02136908;
extern u8 data_0213692c;
extern u8 data_02136944;
extern u8 data_0213695c;
extern u8 data_02136970;
extern u16 data_02140028;
extern u16 data_02140038;
extern s32 gWhStep;
extern s32 gWhSysState;
extern s32 data_0214006c;

/* Measurement callback: keeps the least busy channel, moves to the next one and sets state 7 when all are
 * measured. */
void WH_StateOutMeasureChannel(void *arg0) {
    s32 v2;
    s32 r;
    u16 v4;
    u16 res;
    u32 t;
    u16 tv;
    u16 a8;
    u16 a10;
    s32 k;
    enum {
        NINE = 9
    } nine;
    enum {
        SEVEN = 7
    } seven;

    Wireless_DebugPrintf(&data_02136970, &data_021357dc, gWhSysState);
    t = *(u16 *) ((u8 *) arg0 + 2);
    if (t != 0) {
        if ((s32) t >= 0 && t < 0x17U) {
            v2 = *(s32 *) (&data_02135a6c + t * 4);
        } else {
            v2 = (s32) &data_02135104;
        }
        Wireless_DebugPrintf(&data_0213695c, &data_021357dc, v2);
        tv = *(u16 *) ((u8 *) arg0 + 2);
        if (gWhSysState != 9) {
            data_0214006c = (s32) tv;
        }
        Wireless_DebugPrintf(&data_02135b2c, *(s32 *) (&data_02135a44 + gWhSysState * 4));
        nine        = 9;
        k           = nine;
        r           = *(s32 *) (&data_02135a44 + k * 4);
        gWhSysState = k;
        Wireless_DebugPrintf(&data_02135b34, r);
        return;
    }
    Wireless_DebugPrintf(&data_02136944, *(u16 *) ((u8 *) arg0 + 8), *(u16 *) ((u8 *) arg0 + 0xA));
    a8  = *(u16 *) ((u8 *) arg0 + 8);
    a10 = *(u16 *) ((u8 *) arg0 + 0xA);
    if ((u32) data_02140038 > (u32) a10) {
        data_02140038 = a10;
        data_02140028 = a8;
    }
    v4 = a8 + 1;
    Wireless_DebugPrintf(&data_021368e0, &data_021356e0, WH_GetSystemState());
    gWhStep = 0x18;
    r       = WM_GetAllowedChannel();
    if (r == 0x8000) {
        Wireless_DebugPrintf(&data_021368cc, &data_021356e0, WH_GetWMErrCodeName(3));
        WH_SetError(3);
        Wireless_DebugPrintf(&data_02136894);
        WH_ChangeSysState(9);
        res = 3;
    } else if (r == 0) {
        Wireless_DebugPrintf(&data_02136880, &data_021356e0, WH_GetWMErrCodeName(0x16));
        WH_SetError(0x16);
        Wireless_DebugPrintf(&data_02136850);
        WH_ChangeSysState(9);
        res = 0x18;
    } else {
        res = v4;
        if (!((1 << (res - 1)) & r)) {
            for (;;) {
                res = res + 1;
                if ((u32) res > 0x10U) {
                    res = 0x18;
                    goto join;
                }
                if ((1 << (res - 1)) & r) {
                    break;
                }
            }
        }
        {
            r = WHi_MeasureChannel(WH_StateOutMeasureChannel, res);
            if (r != 2) {
                Wireless_DebugPrintf(&data_02136830, r);
                res = (u16) r;
            } else {
                Wireless_DebugPrintf(&data_0213680c);
                res = (u16) r;
            }
        }
    }
join:
    if (res == 0x18) {
        Wireless_DebugPrintf(&data_0213692c, (s32) data_02140028);
        Wireless_DebugPrintf(&data_02135b2c, *(s32 *) (&data_02135a44 + gWhSysState * 4));
        seven       = 7;
        k           = seven;
        r           = *(s32 *) (&data_02135a44 + k * 4);
        gWhSysState = k;
        Wireless_DebugPrintf(&data_02135b34, r);
        Wireless_DebugPrintf(&data_02136908);
    } else if (res != 2) {
        if ((s32) res >= 0 && res < 0x17U) {
            v2 = *(s32 *) (&data_02135a6c + res * 4);
        } else {
            v2 = (s32) &data_02135104;
        }
        Wireless_DebugPrintf(&data_021368f4, &data_021357dc, v2);
        if (gWhSysState != 9) {
            data_0214006c = (s32) res;
        }
        Wireless_DebugPrintf(&data_02135b2c, *(s32 *) (&data_02135a44 + gWhSysState * 4));
        nine        = 9;
        k           = nine;
        r           = *(s32 *) (&data_02135a44 + k * 4);
        gWhSysState = k;
        Wireless_DebugPrintf(&data_02135b34, r);
    }
    gWhStep = 0x19;
}
