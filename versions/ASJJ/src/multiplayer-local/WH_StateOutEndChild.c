/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u32 gWhSysState;
extern u8 data_021363fc;
extern u8 data_02134ef8;
extern u8 data_02135698;
extern u8 data_02134d30;
extern u8 data_021363e8;
extern u8 data_0213fcd4;
extern u32 data_02135670;
extern u8 data_02135758;
extern u8 data_02135760;
extern u32 gWhStep;
extern void Wireless_DebugPrintf(void *, void *, u32);

/* Client disconnect callback: puts the module back to idle or records the error. */
void WH_StateOutEndChild(u8 *msg) {
    s32 errCode;
    u32 errName;
    enum {
        ONE = 1
    } one;
    Wireless_DebugPrintf(&data_021363fc, &data_02134ef8, gWhSysState);
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0 && gWhSysState != 8) {
        if (errCode >= 0 && (u32) errCode < 0x17) {
            errName = ((u32 *) &data_02135698)[errCode];
        } else {
            errName = (u32) &data_02134d30;
        }
        Wireless_DebugPrintf(&data_021363e8, &data_02134ef8, errName);
        {
            u32 errCopy = *(u16 *) (msg + 2);
            if (gWhSysState != 9) {
                *(u32 *) &data_0213fcd4 = errCopy;
            }
        }
        return;
    }
    Wireless_DebugPrintf(&data_02135758, (void *) ((u32 *) &data_02135670)[gWhSysState], gWhSysState);
    gWhSysState = 1;
    one         = 1;
    Wireless_DebugPrintf(&data_02135760, (void *) ((u32 *) &data_02135670)[one], (u32) &gWhSysState);
    gWhStep = 0xB;
}
