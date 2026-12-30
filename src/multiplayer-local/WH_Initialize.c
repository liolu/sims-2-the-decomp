/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u32 data_02135240;
extern u32 data_02135248;
extern s32 data_0213524c;
extern s32 data_02135250;
extern u32 data_021401a4;
extern s32 data_02140198;
extern u32 data_02140188;
extern u32 data_0214018c;
extern u32 data_02140180;
extern u32 data_021401b0;
extern u32 data_02140194;
extern u16 data_0214016c;
extern u16 data_0214017c;
extern u32 data_021401ac;
extern u32 data_021401b4;
extern u32 gWhStep;
extern char data_02135d48[];
extern char data_02135d60[];
extern char data_02135f44[];
extern char data_02135f30[];
extern char data_02135488[];
extern u8 data_02140dc0[];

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
    data_021401a4 = *MaxU(&data_02135240, &data_02135248);
    data_02140198 = *MaxS(&data_0213524c, &data_02135250);
    if (data_02140188 == 0) {
        Wireless_DebugPrintf(data_02135d48, data_021401a4);
        data_0214018c = Mem_NewArray(data_021401a4 + 0x1f, 3, 4);
        data_02140188 = (data_0214018c + 0x1f) & ~0x1f;
    }
    if (data_02140180 == 0) {
        Wireless_DebugPrintf(data_02135d60, data_02140198);
        data_021401b0 = Mem_NewArray(data_02140198 + 0x1f, 3, 4);
        data_02140180 = (data_021401b0 + 0x1f) & ~0x1f;
    }
    Wireless_DebugPrintf(data_02135d48, data_021401a4);
    Wireless_DebugPrintf(data_02135d60, data_02140198);
    data_02140194 = 0;
    data_0214016c = 0;
    data_0214017c = 1;
    data_021401ac = 0;
    data_021401b4 = 0;
    Wireless_DebugPrintf(data_02135f44, data_02135488, WH_GetSystemState());
    gWhStep = 0x2e;
    errCode = WM_Init(data_02140dc0, 2);
    if (errCode != 0) {
        Wireless_DebugPrintf(data_02135f30, data_02135488, WH_GetWMErrCodeName());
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
