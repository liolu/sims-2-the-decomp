/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 GX_ResetBankForSubBGExtPltt();
extern s32 data_02145a64;

/* Prepares the loading of the background extended palettes of the sub screen: takes the VRAM bank from the display
 * and remembers its number. */
void GXS_BeginLoadBGExtPltt(void) {
    data_02145a64 = GX_ResetBankForSubBGExtPltt();
}
