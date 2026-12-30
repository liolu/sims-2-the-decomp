/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u32 data_02134d2c;
extern u32 data_02134d34;
extern s32 data_02134d38;
extern s32 data_02134d3c;
extern u32 data_0213fccc;
extern s32 data_0213fcc0;
extern u32 data_0213fcb0;
extern u32 data_0213fcb4;
extern u32 data_0213fca8;
extern u32 data_0213fcd8;
extern u32 data_0213fcbc;
extern u16 data_0213fc94;
extern u16 data_0213fca4;
extern u32 data_0213fcd4;
extern u32 data_0213fcdc;
extern u32 gWhStep;
extern char data_02135834[];
extern char data_0213584c[];
extern char data_02135a30[];
extern char data_02135a1c[];
extern char data_02134f74[];
extern u8 data_021408e0[];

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
    data_0213fccc = *MaxU(&data_02134d2c, &data_02134d34);
    data_0213fcc0 = *MaxS(&data_02134d38, &data_02134d3c);
    if (data_0213fcb0 == 0) {
        Wireless_DebugPrintf(data_02135834, data_0213fccc);
        data_0213fcb4 = Mem_NewArray(data_0213fccc + 0x1f, 3, 4);
        data_0213fcb0 = (data_0213fcb4 + 0x1f) & ~0x1f;
    }
    if (data_0213fca8 == 0) {
        Wireless_DebugPrintf(data_0213584c, data_0213fcc0);
        data_0213fcd8 = Mem_NewArray(data_0213fcc0 + 0x1f, 3, 4);
        data_0213fca8 = (data_0213fcd8 + 0x1f) & ~0x1f;
    }
    Wireless_DebugPrintf(data_02135834, data_0213fccc);
    Wireless_DebugPrintf(data_0213584c, data_0213fcc0);
    data_0213fcbc = 0;
    data_0213fc94 = 0;
    data_0213fca4 = 1;
    data_0213fcd4 = 0;
    data_0213fcdc = 0;
    Wireless_DebugPrintf(data_02135a30, data_02134f74, WH_GetSystemState());
    gWhStep = 0x2e;
    errCode = WM_Init(data_021408e0, 2);
    if (errCode != 0) {
        Wireless_DebugPrintf(data_02135a1c, data_02134f74, WH_GetWMErrCodeName());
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
