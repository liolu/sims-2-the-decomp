/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Library function (cartridge files): returns the size of the overlay file (compressed size if compressed). */
u32 FSi_GetOverlayBinarySize(void *overlay) {
    if (M2C_FIELD(overlay, u8 *, 0x1F) & 1) {
        return (u32) (M2C_FIELD(overlay, s32 *, 0x1C) << 8) >> 8;
    }
    return M2C_FIELD(overlay, u32 *, 8);
}
