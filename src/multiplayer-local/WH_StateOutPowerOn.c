/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Wireless_DebugPrintf(s32, s32, s32);

extern u8 gWhSysState;
extern u8 data_02136018;
extern u8 data_02135358;
extern u8 data_02135bac;
extern u8 data_02135244;
extern u8 data_02136004;
extern u8 data_021401ac;
extern u8 data_02135b84;
extern u8 data_02135c6c;
extern u8 data_02135c74;
extern u8 gWhStep;

typedef enum {
    ONE = 1
} E1;

/* Wireless power-on callback: puts the module to idle or records the error. */
void WH_StateOutPowerOn(u8 *msg) {
    s32 errCode;
    s32 errName;
    E1 one;

    Wireless_DebugPrintf((s32) &data_02136018, (s32) &data_02135358, *(s32 *) &gWhSysState);
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0) {
        if (errCode >= 0 && (u32) errCode < 0x17) {
            errName = ((s32 *) &data_02135bac)[errCode];
        } else {
            errName = (s32) &data_02135244;
        }
        Wireless_DebugPrintf((s32) &data_02136004, (s32) ((u8 *) &data_02135358 + 0), errName);
        errCode = *(u16 *) (msg + 2);
        if (*(s32 *) &gWhSysState != 9) {
            *(s32 *) &data_021401ac = errCode;
        }
        return;
    }
    Wireless_DebugPrintf((s32) &data_02135c6c, ((s32 *) &data_02135b84)[*(s32 *) &gWhSysState], *(s32 *) &gWhSysState);
    one                   = ONE;
    *(s32 *) &gWhSysState = one;
    Wireless_DebugPrintf((s32) &data_02135c74, ((s32 *) &data_02135b84)[one], (s32) &gWhSysState);
    *(s32 *) &gWhStep = 0x32;
}
