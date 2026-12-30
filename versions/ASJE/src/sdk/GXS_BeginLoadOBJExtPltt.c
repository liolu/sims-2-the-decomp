/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 GX_ResetBankForSubOBJExtPltt();
extern s32 data_02145e1c;

/* Library function: prepares the loading of the sprite extended palettes of the sub screen. */
void GXS_BeginLoadOBJExtPltt(void) {
    data_02145e1c = GX_ResetBankForSubOBJExtPltt();
}
