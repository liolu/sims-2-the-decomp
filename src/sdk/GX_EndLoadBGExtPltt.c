/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void GX_SetBankForBGExtPltt(M2C_UNK);
void MI_WaitDma(M2C_UNK);

extern s32 data_02138d28;
extern s32 data_02145f50;
extern s32 data_02145f54;
extern s32 data_02145f58;

/* Library function: ends the loading of the background extended palettes. */
void GX_EndLoadBGExtPltt(void) {
    if (data_02138d28 != -1) {
        MI_WaitDma(data_02138d28);
    }
    GX_SetBankForBGExtPltt(data_02145f58);
    data_02145f58 = 0;
    data_02145f54 = 0;
    data_02145f50 = 0;
}
