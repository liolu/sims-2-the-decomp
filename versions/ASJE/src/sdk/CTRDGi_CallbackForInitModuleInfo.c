/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK OS_Terminate();
extern s16 data_021493e0;

/* Library function: PXI callback used while initializing the cartridge information. */
void CTRDGi_CallbackForInitModuleInfo(s32 tag, s32 data) {
    if ((data & 0x3F) == 1) {
        data_021493e0 = 1;
        return;
    }
    OS_Terminate();
}
