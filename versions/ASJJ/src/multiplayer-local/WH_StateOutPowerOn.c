/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Wireless_DebugPrintf(s32, s32, s32);

extern u8 gWhSysState;
extern u8 data_02135b04;
extern u8 data_02134e44;
extern u8 data_02135698;
extern u8 data_02134d30;
extern u8 data_02135af0;
extern u8 data_0213fcd4;
extern u8 data_02135670;
extern u8 data_02135758;
extern u8 data_02135760;
extern u8 gWhStep;

typedef enum {
    ONE = 1
} E1;

/* Wireless power-on callback: puts the module to idle or records the error. */
void WH_StateOutPowerOn(u8 *msg) {
    s32 errCode;
    s32 errName;
    E1 one;

    Wireless_DebugPrintf((s32) &data_02135b04, (s32) &data_02134e44, *(s32 *) &gWhSysState);
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0) {
        if (errCode >= 0 && (u32) errCode < 0x17) {
            errName = ((s32 *) &data_02135698)[errCode];
        } else {
            errName = (s32) &data_02134d30;
        }
        Wireless_DebugPrintf((s32) &data_02135af0, (s32) ((u8 *) &data_02134e44 + 0), errName);
        errCode = *(u16 *) (msg + 2);
        if (*(s32 *) &gWhSysState != 9) {
            *(s32 *) &data_0213fcd4 = errCode;
        }
        return;
    }
    Wireless_DebugPrintf((s32) &data_02135758, ((s32 *) &data_02135670)[*(s32 *) &gWhSysState], *(s32 *) &gWhSysState);
    one                   = ONE;
    *(s32 *) &gWhSysState = one;
    Wireless_DebugPrintf((s32) &data_02135760, ((s32 *) &data_02135670)[one], (s32) &gWhSysState);
    *(s32 *) &gWhStep = 0x32;
}
