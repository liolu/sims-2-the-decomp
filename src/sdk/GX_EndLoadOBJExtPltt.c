/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void GX_SetBankForOBJExtPltt(M2C_UNK);
void MI_WaitDma(M2C_UNK);

extern s32 data_02138d28;
extern s32 data_02145f48;
extern s32 data_02145f4c;

/* Library function: ends the loading of the sprite extended palettes. */
void GX_EndLoadOBJExtPltt(void) {
    if (data_02138d28 != -1) {
        MI_WaitDma(data_02138d28);
    }
    GX_SetBankForOBJExtPltt(data_02145f4c);
    data_02145f4c = 0;
    data_02145f48 = 0;
}
