/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u32 data_02135100;
extern u32 data_02135108;
extern s32 data_0213510c;
extern s32 data_02135110;
extern u32 data_02140064;
extern s32 data_02140058;
extern u32 data_02140048;
extern u32 data_0214004c;
extern u32 data_02140040;
extern u32 data_02140070;
extern u32 data_02140054;
extern u16 data_0214002c;
extern u16 data_0214003c;
extern u32 data_0214006c;
extern u32 data_02140074;
extern u32 gWhStep;
extern char data_02135c08[];
extern char data_02135c20[];
extern char data_02135e04[];
extern char data_02135df0[];
extern char data_02135348[];
extern u8 data_02140c80[];

void Wireless_DebugPrintf(const char *fmt, ...);
u32 Mem_NewArray(u32 size, s32 heap, s32 align);
s32 WH_GetSystemState(void);
s32 WM_Init(void *a, u16 b);
s32 WH_GetWMErrCodeName(void);
void WH_SetError(s32 a);
void WH_ChangeSysState(s32 a);
s32 WH_StateInEnable(void);
s32 WH_StateInPowerOn(void);

static inline u32 *MaxU(u32 *a, u32 *b) {
    return *a < *b ? b : a;
}
static inline s32 *MaxS(s32 *a, s32 *b) {
    return *a < *b ? b : a;
}

/* Allocates the send and receive buffers, initializes wireless, enables it and powers it on; returns 1 on success. */
s32 WH_Initialize(void) {
    s32 errCode;
    s32 ok;
    data_02140064 = *MaxU(&data_02135100, &data_02135108);
    data_02140058 = *MaxS(&data_0213510c, &data_02135110);
    if (data_02140048 == 0) {
        Wireless_DebugPrintf(data_02135c08, data_02140064);
        data_0214004c = Mem_NewArray(data_02140064 + 0x1f, 3, 4);
        data_02140048 = (data_0214004c + 0x1f) & ~0x1f;
    }
    if (data_02140040 == 0) {
        Wireless_DebugPrintf(data_02135c20, data_02140058);
        data_02140070 = Mem_NewArray(data_02140058 + 0x1f, 3, 4);
        data_02140040 = (data_02140070 + 0x1f) & ~0x1f;
    }
    Wireless_DebugPrintf(data_02135c08, data_02140064);
    Wireless_DebugPrintf(data_02135c20, data_02140058);
    data_02140054 = 0;
    data_0214002c = 0;
    data_0214003c = 1;
    data_0214006c = 0;
    data_02140074 = 0;
    Wireless_DebugPrintf(data_02135e04, data_02135348, WH_GetSystemState());
    gWhStep = 0x2e;
    errCode = WM_Init(data_02140c80, 2);
    if (errCode != 0) {
        Wireless_DebugPrintf(data_02135df0, data_02135348, WH_GetWMErrCodeName());
        WH_SetError(errCode);
        ok = 0;
    } else {
        WH_ChangeSysState(3);
        if (WH_StateInEnable() == 0) {
            ok = 0;
        } else if (WH_StateInPowerOn() == 0) {
            ok = 0;
        } else {
            ok = 1;
        }
    }
    return ok != 0;
}
