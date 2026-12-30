/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

s32 GX_ResetBankForSubBGExtPltt();

/* Prepares the loading of the background extended palettes of the sub screen: takes the VRAM bank from the display
 * and remembers its number. */
void GXS_BeginLoadBGExtPltt(void) {
    data_02145f44 = GX_ResetBankForSubBGExtPltt();
}
