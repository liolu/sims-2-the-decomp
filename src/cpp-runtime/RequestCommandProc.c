/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 PXI_SendWordByFifo(M2C_UNK, M2C_UNK, M2C_UNK);

/* Library function: processes command requests. */
void RequestCommandProc(void) {
    do {

    } while (PXI_SendWordByFifo(7, 0, 0) < 0);
}
