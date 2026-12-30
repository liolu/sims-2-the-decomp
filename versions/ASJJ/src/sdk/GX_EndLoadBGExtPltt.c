/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void GX_SetBankForBGExtPltt(M2C_UNK);
void MI_WaitDma(M2C_UNK);

extern s32 data_02138814;
extern s32 data_02145a70;
extern s32 data_02145a74;
extern s32 data_02145a78;

/* Library function: ends the loading of the background extended palettes. */
void GX_EndLoadBGExtPltt(void) {
    if (data_02138814 != -1) {
        MI_WaitDma(data_02138814);
    }
    GX_SetBankForBGExtPltt(data_02145a78);
    data_02145a78 = 0;
    data_02145a74 = 0;
    data_02145a70 = 0;
}
