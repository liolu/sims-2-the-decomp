/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void GX_SetBankForClearImage(M2C_UNK);
void MI_WaitDma(M2C_UNK);

extern s32 data_02138d28;
extern s32 gGxClearImageBank;
extern s32 data_02145f70;

/* Ends the loading of the 3D clear image: waits for the DMA, gives the VRAM bank gGxClearImageBank back to the
 * display and forgets the address. */
void GX_EndLoadClearImage(void) {
    if (data_02138d28 != -1) {
        MI_WaitDma(data_02138d28);
    }
    GX_SetBankForClearImage(gGxClearImageBank);
    gGxClearImageBank = 0;
    data_02145f70     = 0;
}
