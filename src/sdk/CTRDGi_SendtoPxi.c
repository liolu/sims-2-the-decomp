/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK WaitByLoop(M2C_UNK);
s32 PXI_SendWordByFifo(M2C_UNK, M2C_UNK, M2C_UNK);

/* Library function: sends a cartridge message to the ARM7. */
void CTRDGi_SendtoPxi(M2C_UNK message) {
    if (PXI_SendWordByFifo(0xD, message, 0) == 0) {
        return;
    }
    do {
        WaitByLoop(1);
    } while (PXI_SendWordByFifo(0xD, message, 0) != 0);
}
