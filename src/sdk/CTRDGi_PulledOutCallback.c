/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK OS_Terminate();
M2C_UNK CTRDG_TerminateForPulledOut();
extern s32 (*data_0214952c)();

/* Library function: PXI callback telling that the GBA cartridge was pulled out. */
void CTRDGi_PulledOutCallback(s32 tag, s32 data) {
    s32 var_r0;

    if ((data & 0x3F) == 0x11) {
        var_r0 = 0;
        if (data_0214952c != NULL) {
            var_r0 = data_0214952c();
        }
        if (var_r0 == 0) {
            return;
        }
        CTRDG_TerminateForPulledOut();
        return;
    }
    OS_Terminate();
}
