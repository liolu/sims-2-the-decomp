/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void GX_SetBankForOBJExtPltt(M2C_UNK);
void MI_WaitDma(M2C_UNK);

extern s32 data_02138be8;
extern s32 data_02145e08;
extern s32 data_02145e0c;

/* Library function: ends the loading of the sprite extended palettes. */
void GX_EndLoadOBJExtPltt(void) {
    if (data_02138be8 != -1) {
        MI_WaitDma(data_02138be8);
    }
    GX_SetBankForOBJExtPltt(data_02145e0c);
    data_02145e0c = 0;
    data_02145e08 = 0;
}
