/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Wireless_DebugPrintf(void *, void *, void *);

extern u8 data_02135244;
extern u8 data_02135b64;
extern u8 data_02135bac;
extern u8 data_02136250;
extern u8 data_02136264;
extern u8 *gWhSysState;
extern u8 data_021401ac;
extern u8 gWhStep;

/* Callback for the start of host key sharing: records any error and signals the finished step. */
void WH_StateOutStartParentKeyShare(u8 *msg) {
    u8 *errName;
    u16 errCode;

    Wireless_DebugPrintf(&data_02136264, &data_02135b64, gWhSysState);
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0) {
        if (((s32) errCode >= 0) && ((u32) errCode < 0x17U)) {
            errName = ((u8 **) &data_02135bac)[errCode];
        } else {
            errName = &data_02135244;
        }
        Wireless_DebugPrintf(&data_02136250, &data_02135b64, errName);
        errCode = *(u16 *) (msg + 2);
        if (gWhSysState != (u8 *) 9) {
            *(s32 *) &data_021401ac = errCode;
        }
    }
    *(s32 *) &gWhStep = 0x2B;
}
