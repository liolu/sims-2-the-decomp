/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 WMi_CheckStateEx(M2C_UNK, M2C_UNK);
void *WMi_GetSystemWork();
s32 WMi_SendCommand(M2C_UNK, M2C_UNK);
M2C_UNK WMi_SetCallbackTable(M2C_UNK, M2C_UNK);

/* Library function: measures the usage of a wireless channel. */
s32 WM_MeasureChannel(M2C_UNK callback, s16 arg1, s16 arg2, s16 arg3, u16 arg4) {
    s32 temp_r0;
    s32 var_r0;
    void *temp_r3;
    void *systemWork;

    systemWork = WMi_GetSystemWork();
    temp_r0    = WMi_CheckStateEx(1, 2);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    WMi_SetCallbackTable(0x1E, callback);
    temp_r3                      = M2C_FIELD(systemWork, void **, 0xC);
    M2C_FIELD(temp_r3, s16 *, 0) = 0x1E;
    M2C_FIELD(temp_r3, s16 *, 2) = arg1;
    M2C_FIELD(temp_r3, s16 *, 4) = arg2;
    M2C_FIELD(temp_r3, s16 *, 6) = arg3;
    M2C_FIELD(temp_r3, u16 *, 8) = arg4;
    var_r0                       = WMi_SendCommand(0x1E, 0);
    if (var_r0 == 0) {
        var_r0 = 2;
    }
    return var_r0;
}
