#include "m2c.h"

extern M2C_UNK data_02134d30;
extern M2C_UNK data_02135698;

/* Library function: returns the name of a wireless error code. */
M2C_UNK *WH_GetWMErrCodeName(s32 errCode) {
    if ((errCode >= 0) && ((u32) errCode < 0x17U)) {
        return *((M2C_UNK *) ((s8 *) &data_02135698 + (errCode * 4)));
    }
    return &data_02134d30;
}
