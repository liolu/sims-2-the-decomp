/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void GX_SetBankForTexPltt(M2C_UNK);
void MI_WaitDma(M2C_UNK);

extern s32 data_02138814;
extern s32 data_02145a88;
extern s32 data_02145a8c;

/* Library function: ends the loading of texture palettes. */
void GX_EndLoadTexPltt(void) {
    if (data_02138814 != -1) {
        MI_WaitDma(data_02138814);
    }
    GX_SetBankForTexPltt(data_02145a8c);
    data_02145a8c = 0;
    data_02145a88 = 0;
}
