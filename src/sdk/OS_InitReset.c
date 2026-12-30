/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK PXI_Init();
s32 PXI_IsCallbackReady(M2C_UNK, M2C_UNK);
M2C_UNK PXI_SetFifoRecvCallback(M2C_UNK, M2C_UNK *);
extern u16 data_02146324;
extern M2C_UNK OSi_CommonCallback;

/* Library function: initializes the reset handling. */
void OS_InitReset(void) {
    if (data_02146324 != 0) {
        return;
    }
    data_02146324 = 1;
    PXI_Init();
    do {

    } while (PXI_IsCallbackReady(0xC, 1) == 0);
    PXI_SetFifoRecvCallback(0xC, &OSi_CommonCallback);
}
