/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void GX_SetBankForSubBGExtPltt(M2C_UNK);
void MI_WaitDma(M2C_UNK);

extern s32 data_02138d28;
extern s32 data_02145f44;

/* Ends the loading of the background extended palettes of the sub screen: waits for the DMA then gives the VRAM
 * bank back to the display. */
void GXS_EndLoadBGExtPltt(void) {
    if (data_02138d28 != -1) {
        MI_WaitDma(data_02138d28);
    }
    GX_SetBankForSubBGExtPltt(data_02145f44);
    data_02145f44 = 0;
}
