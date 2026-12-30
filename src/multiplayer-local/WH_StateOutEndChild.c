/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u32 gWhSysState;
extern u8 data_02136910;
extern u8 data_0213540c;
extern u8 data_02135bac;
extern u8 data_02135244;
extern u8 data_021368fc;
extern u8 data_021401ac;
extern u32 data_02135b84;
extern u8 data_02135c6c;
extern u8 data_02135c74;
extern u32 gWhStep;
extern void Wireless_DebugPrintf(void *, void *, u32);

/* Client disconnect callback: puts the module back to idle or records the error. */
void WH_StateOutEndChild(u8 *msg) {
    s32 errCode;
    u32 errName;
    enum {
        ONE = 1
    } one;
    Wireless_DebugPrintf(&data_02136910, &data_0213540c, gWhSysState);
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0 && gWhSysState != 8) {
        if (errCode >= 0 && (u32) errCode < 0x17) {
            errName = ((u32 *) &data_02135bac)[errCode];
        } else {
            errName = (u32) &data_02135244;
        }
        Wireless_DebugPrintf(&data_021368fc, &data_0213540c, errName);
        {
            u32 errCopy = *(u16 *) (msg + 2);
            if (gWhSysState != 9) {
                *(u32 *) &data_021401ac = errCopy;
            }
        }
        return;
    }
    Wireless_DebugPrintf(&data_02135c6c, (void *) ((u32 *) &data_02135b84)[gWhSysState], gWhSysState);
    gWhSysState = 1;
    one         = 1;
    Wireless_DebugPrintf(&data_02135c74, (void *) ((u32 *) &data_02135b84)[one], (u32) &gWhSysState);
    gWhStep = 0xB;
}
