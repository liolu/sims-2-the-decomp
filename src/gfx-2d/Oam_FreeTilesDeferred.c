/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Oam_MarkTilesFreedLater(M2C_UNK, u16);

/* Frees at the next frame byteCount bytes of sprite tiles starting at firstTile; is32ByteUnits = 32-byte units,
 * otherwise 64. */
void Oam_FreeTilesDeferred(M2C_UNK firstTile, u32 byteCount, s32 is32ByteUnits) {
    u32 tileCount;

    if (byteCount == 0) {
        return;
    }
    if (is32ByteUnits != 0) {
        tileCount = byteCount >> 5;
    } else {
        tileCount = byteCount >> 6;
    }
    Oam_MarkTilesFreedLater(firstTile, (u16) tileCount);
}
