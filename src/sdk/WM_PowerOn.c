/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 WMi_CheckStateEx(M2C_UNK, M2C_UNK);
s32 WMi_SendCommand(M2C_UNK, M2C_UNK);
M2C_UNK WMi_SetCallbackTable(M2C_UNK, M2C_UNK);

/* Library function: powers the wireless hardware on. */
s32 WM_PowerOn(M2C_UNK callback) {
    s32 temp_r0;
    s32 var_r0;

    temp_r0 = WMi_CheckStateEx(1, 1);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    WMi_SetCallbackTable(5, callback);
    var_r0 = WMi_SendCommand(5, 0);
    if (var_r0 == 0) {
        var_r0 = 2;
    }
    return var_r0;
}
