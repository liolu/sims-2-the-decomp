/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

s32 GX_ResetBankForSubOBJExtPltt();

/* Library function: prepares the loading of the sprite extended palettes of the sub screen. */
void GXS_BeginLoadOBJExtPltt(void) {
    data_02145f5c = GX_ResetBankForSubOBJExtPltt();
}
