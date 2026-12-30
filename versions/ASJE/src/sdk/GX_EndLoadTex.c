/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void GX_SetBankForTex(M2C_UNK);
void MI_WaitDma(M2C_UNK);

extern s32 data_02138be8;
extern s32 data_02145e24;
extern s32 data_02145e34;
extern s32 data_02145e38;
extern s32 data_02145e3c;

/* Library function: ends the loading of textures. */
void GX_EndLoadTex(void) {
    if (data_02138be8 != -1) {
        MI_WaitDma(data_02138be8);
    }
    GX_SetBankForTex(data_02145e34);
    data_02145e3c = 0;
    data_02145e38 = 0;
    data_02145e24 = 0;
    data_02145e34 = 0;
}
