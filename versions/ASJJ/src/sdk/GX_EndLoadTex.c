/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void GX_SetBankForTex(M2C_UNK);
void MI_WaitDma(M2C_UNK);

extern s32 data_02138814;
extern s32 data_02145a84;
extern s32 data_02145a94;
extern s32 data_02145a98;
extern s32 data_02145a9c;

/* Library function: ends the loading of textures. */
void GX_EndLoadTex(void) {
    if (data_02138814 != -1) {
        MI_WaitDma(data_02138814);
    }
    GX_SetBankForTex(data_02145a94);
    data_02145a9c = 0;
    data_02145a98 = 0;
    data_02145a84 = 0;
    data_02145a94 = 0;
}
