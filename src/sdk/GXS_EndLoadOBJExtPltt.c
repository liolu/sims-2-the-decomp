/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void GX_SetBankForSubOBJExtPltt(M2C_UNK);
void MI_WaitDma(M2C_UNK);

extern s32 data_02138d28;
extern s32 data_02145f5c;

/* Library function: ends the loading of the sprite extended palettes of the sub screen. */
void GXS_EndLoadOBJExtPltt(void) {
    if (data_02138d28 != -1) {
        MI_WaitDma(data_02138d28);
    }
    GX_SetBankForSubOBJExtPltt(data_02145f5c);
    data_02145f5c = 0;
}
