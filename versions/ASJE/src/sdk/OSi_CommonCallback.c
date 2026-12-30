/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK OS_Terminate();
extern s16 data_021461e8;

/* Library function: PXI callback of the system. */
void OSi_CommonCallback(s32 tag, s32 data) {
    if (((u32) ((data & 0x7F00) << 8) >> 0x10) == 0x10) {
        data_021461e8 = 1;
        return;
    }
    OS_Terminate();
}
