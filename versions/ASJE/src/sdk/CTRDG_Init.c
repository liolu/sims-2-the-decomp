/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK CTRDGi_InitCommon();
M2C_UNK CTRDGi_InitModuleInfo();
M2C_UNK PXI_Init();
s32 PXI_IsCallbackReady(M2C_UNK, M2C_UNK);
M2C_UNK PXI_SetFifoRecvCallback(M2C_UNK, M2C_UNK *);
extern s32 data_021493e8;
extern s32 data_021493ec;
extern M2C_UNK CTRDGi_PulledOutCallback;
extern M2C_UNK CTRDGi_CallbackForInitModuleInfo;

/* Library function: initializes the GBA cartridge slot. */
void CTRDG_Init(void) {
    if (data_021493e8 != 0) {
        return;
    }
    data_021493e8 = 1;
    CTRDGi_InitCommon();
    PXI_Init();
    do {

    } while (PXI_IsCallbackReady(0xD, 1) == 0);
    PXI_SetFifoRecvCallback(0xD, &CTRDGi_CallbackForInitModuleInfo);
    CTRDGi_InitModuleInfo();
    PXI_SetFifoRecvCallback(0xD, NULL);
    PXI_SetFifoRecvCallback(0xD, &CTRDGi_PulledOutCallback);
    data_021493ec = 0;
}
