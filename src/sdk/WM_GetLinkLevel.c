/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK DC_InvalidateRange(void *, M2C_UNK);
s32 WMi_CheckInitialized();
void *WMi_GetSystemWork();

/* Library function: returns the signal level of the link. */
u16 WM_GetLinkLevel(void) {
    u16 temp_r0;
    void *temp_r2;
    void *systemWork;

    systemWork = WMi_GetSystemWork();
    if (WMi_CheckInitialized() != 0) {
        return 0U;
    }
    DC_InvalidateRange(M2C_FIELD(systemWork, void **, 4), 2);
    temp_r2 = M2C_FIELD(systemWork, void **, 4);
    temp_r0 = M2C_FIELD(temp_r2, u16 *, 0);
    switch (temp_r0) {                              /* irregular */
        case 9:
            DC_InvalidateRange(temp_r2 + 0x17E, 2);
            if (M2C_FIELD(M2C_FIELD(systemWork, void **, 4), u16 *, 0x17E) == 0) {
                return 0U;
            }
        case 10:
        case 11:
            DC_InvalidateRange(M2C_FIELD(systemWork, void **, 4) + 0xB8, 2);
            return M2C_FIELD(M2C_FIELD(systemWork, void **, 4), u16 *, 0xB8);
        default:
            return 0U;
    }
}
