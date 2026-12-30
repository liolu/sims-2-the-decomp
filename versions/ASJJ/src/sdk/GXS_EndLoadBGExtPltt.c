/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void GX_SetBankForSubBGExtPltt(M2C_UNK);
void MI_WaitDma(M2C_UNK);

extern s32 data_02138814;
extern s32 data_02145a64;

/* Ends the loading of the background extended palettes of the sub screen: waits for the DMA then gives the VRAM
 * bank back to the display. */
void GXS_EndLoadBGExtPltt(void) {
    if (data_02138814 != -1) {
        MI_WaitDma(data_02138814);
    }
    GX_SetBankForSubBGExtPltt(data_02145a64);
    data_02145a64 = 0;
}
