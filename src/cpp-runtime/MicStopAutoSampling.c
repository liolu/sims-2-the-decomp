/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 PXI_SendWordByFifo(M2C_UNK, s32, M2C_UNK);

/* Library function: stops automatic microphone sampling. */
s32 MicStopAutoSampling(void) {
    if (PXI_SendWordByFifo(9, 0x03004200, 0) >= 0) {
        return 1;
    }
    return 0;
}
