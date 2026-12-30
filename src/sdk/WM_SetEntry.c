/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 WMi_CheckStateEx(M2C_UNK, M2C_UNK, M2C_UNK);
s32 WMi_SendCommand(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK WMi_SetCallbackTable(M2C_UNK, M2C_UNK);

/* Library function: allows or refuses new connections to the host. */
s32 WM_SetEntry(M2C_UNK callback, M2C_UNK enable) {
    s32 temp_r0;
    s32 var_r0;

    temp_r0 = WMi_CheckStateEx(2, 7, 9);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    WMi_SetCallbackTable(0x21, callback);
    var_r0 = WMi_SendCommand(0x21, 1, enable);
    if (var_r0 == 0) {
        var_r0 = 2;
    }
    return var_r0;
}
