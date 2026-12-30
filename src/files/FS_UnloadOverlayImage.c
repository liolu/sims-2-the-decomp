/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK FS_EndOverlay();

/* Library function (cartridge files): ends the overlay and returns 1. */
s32 FS_UnloadOverlayImage(void) {
    FS_EndOverlay();
    return 1;
}
