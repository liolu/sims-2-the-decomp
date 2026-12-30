/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Oam_MarkTilesFree(M2C_UNK, u32);

/* Immediately frees byteCount bytes of sprite tiles starting at firstTile; is32ByteUnits = 32-byte units,
 * otherwise 64. */
void Oam_FreeTiles(M2C_UNK firstTile, s32 byteCount, s32 is32ByteUnits) {
    u32 tileCount;

    if (is32ByteUnits != 0) {
        tileCount = (u32) (byteCount << 0xB) >> 0x10;
    } else {
        tileCount = (u32) (byteCount << 0xA) >> 0x10;
    }
    Oam_MarkTilesFree(firstTile, tileCount);
}
