/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 WMi_CheckStateEx(M2C_UNK, M2C_UNK);
s32 WMi_SendCommand(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK WMi_SetCallbackTable(M2C_UNK, M2C_UNK);

/* Checks that the wireless is idle, stores the callback callback and sends command 8 (start hosting) with arg1 to
 * the ARM7. */
s32 WMi_StartParentEx(M2C_UNK callback, M2C_UNK arg1) {
    s32 temp_r0;
    s32 var_r0;

    temp_r0 = WMi_CheckStateEx(1, 2);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    WMi_SetCallbackTable(8, callback);
    var_r0 = WMi_SendCommand(8, 1, arg1);
    if (var_r0 == 0) {
        var_r0 = 2;
    }
    return var_r0;
}
