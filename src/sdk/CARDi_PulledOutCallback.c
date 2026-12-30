/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK OS_Terminate();
M2C_UNK CARD_TerminateForPulledOut();
extern s32 data_02148a80;
extern s32 (*gCardPulledOutCallback)();

/* Library function: PXI callback telling that the game card was pulled out. */
void CARDi_PulledOutCallback(s32 tag, s32 data) {
    s32 var_r0;

    if ((data & 0x3F) == 0x11) {
        var_r0        = 1;
        data_02148a80 = 1;
        if (gCardPulledOutCallback != NULL) {
            var_r0 = gCardPulledOutCallback();
        }
        if (var_r0 == 0) {
            return;
        }
        CARD_TerminateForPulledOut();
        return;
    }
    OS_Terminate();
}
