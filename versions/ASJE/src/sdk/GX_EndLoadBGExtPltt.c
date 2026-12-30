/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void GX_SetBankForBGExtPltt(M2C_UNK);
void MI_WaitDma(M2C_UNK);

extern s32 data_02138be8;
extern s32 data_02145e10;
extern s32 data_02145e14;
extern s32 data_02145e18;

/* Library function: ends the loading of the background extended palettes. */
void GX_EndLoadBGExtPltt(void) {
    if (data_02138be8 != -1) {
        MI_WaitDma(data_02138be8);
    }
    GX_SetBankForBGExtPltt(data_02145e18);
    data_02145e18 = 0;
    data_02145e14 = 0;
    data_02145e10 = 0;
}
