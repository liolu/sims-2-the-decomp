/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK DC_StoreRange(u16 *, s32);
M2C_UNK MI_CpuFill8(void *, M2C_UNK, M2C_UNK);
M2C_UNK MI_CpuCopy8(s32, void *, M2C_UNK);
s32 WMi_CheckStateEx(M2C_UNK, M2C_UNK);
void *WMi_GetSystemWork();
s32 WMi_SendCommand(M2C_UNK, M2C_UNK);
M2C_UNK WMi_SetCallbackTable(M2C_UNK, M2C_UNK);

/* Library function: starts a connection to a host. */
s32 WM_StartConnectEx(M2C_UNK callback, u16 *arg1, s32 arg2, s32 arg3, u16 arg4) {
    s32 temp_r0;
    s32 var_r0;
    void *temp_r4;

    temp_r0 = WMi_CheckStateEx(1, 2);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    if (arg1 == NULL) {
        return 6;
    }
    DC_StoreRange(arg1, *arg1 * 2);
    WMi_SetCallbackTable(0xC, callback);
    temp_r4                       = M2C_FIELD(WMi_GetSystemWork(), void **, 0xC);
    M2C_FIELD(temp_r4, s16 *, 0)  = 0xC;
    M2C_FIELD(temp_r4, u16 **, 4) = arg1;
    if (arg2 != 0) {
        MI_CpuCopy8(arg2, temp_r4 + 8, 0x18);
    } else {
        MI_CpuFill8(temp_r4 + 8, 0, 0x18);
    }
    M2C_FIELD(temp_r4, s32 *, 0x20) = arg3;
    M2C_FIELD(temp_r4, u16 *, 0x26) = arg4;
    var_r0                          = WMi_SendCommand(0xC, 0);
    if (var_r0 == 0) {
        var_r0 = 2;
    }
    return var_r0;
}
