/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Wireless_DebugPrintf(void *, void *, void *);

extern u8 data_02135104;
extern u8 data_02135a24;
extern u8 data_02135a6c;
extern u8 data_02136110;
extern u8 data_02136124;
extern u8 *gWhSysState;
extern u8 data_0214006c;
extern u8 gWhStep;

/* Callback for the start of host key sharing: records any error and signals the finished step. */
void WH_StateOutStartParentKeyShare(u8 *msg) {
    u8 *errName;
    u16 errCode;

    Wireless_DebugPrintf(&data_02136124, &data_02135a24, gWhSysState);
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0) {
        if (((s32) errCode >= 0) && ((u32) errCode < 0x17U)) {
            errName = ((u8 **) &data_02135a6c)[errCode];
        } else {
            errName = &data_02135104;
        }
        Wireless_DebugPrintf(&data_02136110, &data_02135a24, errName);
        errCode = *(u16 *) (msg + 2);
        if (gWhSysState != (u8 *) 9) {
            *(s32 *) &data_0214006c = errCode;
        }
    }
    *(s32 *) &gWhStep = 0x2B;
}
