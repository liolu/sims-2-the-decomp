/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 PXI_SendWordByFifo(M2C_UNK, s32, M2C_UNK);

/* Library function: sends a real time clock command to the other processor. */
s32 RtcSendPxiCommand(s32 command) {
    if (PXI_SendWordByFifo(5, (command << 8) & 0x7F00, 0) >= 0) {
        return 1;
    }
    return 0;
}
