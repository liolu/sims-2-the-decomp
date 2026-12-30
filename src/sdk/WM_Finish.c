/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK PXI_SetFifoRecvCallback(M2C_UNK, M2C_UNK);
M2C_UNK WmClearFifoRecvFlag();
s32 WMi_CheckStateEx(M2C_UNK, M2C_UNK);
s32 WMi_CheckInitialized();
extern s16 data_02148a88;
extern s32 gWmArm9Buf;

/* Library function: ends the wireless library. */
s32 WM_Finish(void) {
    s32 temp_r0;

    if (WMi_CheckInitialized() != 0) {
        return 3;
    }
    temp_r0 = WMi_CheckStateEx(1, 0);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    WmClearFifoRecvFlag();
    PXI_SetFifoRecvCallback(0xA, 0);
    gWmArm9Buf    = 0;
    data_02148a88 = 0;
    return 0;
}
