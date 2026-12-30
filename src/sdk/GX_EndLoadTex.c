/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void GX_SetBankForTex(M2C_UNK);
void MI_WaitDma(M2C_UNK);

extern s32 data_02138d28;
extern s32 data_02145f64;
extern s32 data_02145f74;
extern s32 data_02145f78;
extern s32 data_02145f7c;

/* Library function: ends the loading of textures. */
void GX_EndLoadTex(void) {
    if (data_02138d28 != -1) {
        MI_WaitDma(data_02138d28);
    }
    GX_SetBankForTex(data_02145f74);
    data_02145f7c = 0;
    data_02145f78 = 0;
    data_02145f64 = 0;
    data_02145f74 = 0;
}
