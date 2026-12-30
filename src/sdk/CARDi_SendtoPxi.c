/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK WaitByLoop(M2C_UNK);
s32 PXI_SendWordByFifo(M2C_UNK, M2C_UNK, M2C_UNK);

/* Sends the message msg to the ARM7 on channel 0xE (game card) and retries after a pause waitTime while the queue
 * is full. */
void CARDi_SendtoPxi(M2C_UNK msg, M2C_UNK waitTime) {
    if (PXI_SendWordByFifo(0xE, msg, 0) == 0) {
        return;
    }
    do {
        WaitByLoop(waitTime);
    } while (PXI_SendWordByFifo(0xE, msg, 0) != 0);
}
