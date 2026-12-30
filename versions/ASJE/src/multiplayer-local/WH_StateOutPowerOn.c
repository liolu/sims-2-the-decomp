/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Wireless_DebugPrintf(s32, s32, s32);

extern u8 gWhSysState;
extern u8 data_02135ed8;
extern u8 data_02135218;
extern u8 data_02135a6c;
extern u8 data_02135104;
extern u8 data_02135ec4;
extern u8 data_0214006c;
extern u8 data_02135a44;
extern u8 data_02135b2c;
extern u8 data_02135b34;
extern u8 gWhStep;

typedef enum {
    ONE = 1
} E1;

/* Wireless power-on callback: puts the module to idle or records the error. */
void WH_StateOutPowerOn(u8 *msg) {
    s32 errCode;
    s32 errName;
    E1 one;

    Wireless_DebugPrintf((s32) &data_02135ed8, (s32) &data_02135218, *(s32 *) &gWhSysState);
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0) {
        if (errCode >= 0 && (u32) errCode < 0x17) {
            errName = ((s32 *) &data_02135a6c)[errCode];
        } else {
            errName = (s32) &data_02135104;
        }
        Wireless_DebugPrintf((s32) &data_02135ec4, (s32) ((u8 *) &data_02135218 + 0), errName);
        errCode = *(u16 *) (msg + 2);
        if (*(s32 *) &gWhSysState != 9) {
            *(s32 *) &data_0214006c = errCode;
        }
        return;
    }
    Wireless_DebugPrintf((s32) &data_02135b2c, ((s32 *) &data_02135a44)[*(s32 *) &gWhSysState], *(s32 *) &gWhSysState);
    one                   = ONE;
    *(s32 *) &gWhSysState = one;
    Wireless_DebugPrintf((s32) &data_02135b34, ((s32 *) &data_02135a44)[one], (s32) &gWhSysState);
    *(s32 *) &gWhStep = 0x32;
}
