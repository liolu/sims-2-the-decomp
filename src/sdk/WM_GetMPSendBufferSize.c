/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK DC_InvalidateRange(void *, M2C_UNK);
s32 WMi_CheckStateEx(M2C_UNK, M2C_UNK, M2C_UNK);
void *WMi_GetSystemWork();

/* Library function: returns the size needed for the MP send buffer. */
s32 WM_GetMPSendBufferSize(void) {
    void *temp_r2;
    void *systemWork;

    systemWork = WMi_GetSystemWork();
    if (WMi_CheckStateEx(2, 7, 8) != 0) {
        return 0;
    }
    DC_InvalidateRange(M2C_FIELD(systemWork, void **, 4) + 0xC, 4);
    temp_r2 = M2C_FIELD(systemWork, void **, 4);
    if (M2C_FIELD(temp_r2, s32 *, 0xC) == 1) {
        return 0;
    }
    DC_InvalidateRange(temp_r2 + 0x18E, 4);
    return (M2C_FIELD(M2C_FIELD(systemWork, void **, 4), u16 *, 0x18E) + 0x1F) & ~0x1F;
}
