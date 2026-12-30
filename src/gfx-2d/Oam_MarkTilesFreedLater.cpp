/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern u8 gOamTilesToFree;
extern s32 gScreen;

/* Records tileCount sprite tiles starting at firstTile as to be freed at the next frame (gOamTilesToFree). */
extern "C" void Oam_MarkTilesFreedLater(u32 firstTile, s32 tileCount) {
    u32 temp_r5;
    s32 temp_r2;
    u32 tile;
    s32 bank;
    u8 *temp_r3;
    u32 endTile;
    s32 mask;
    tile = firstTile;
    if (tile == 0xFFFF) {
        return;
    }
    endTile = tile + tileCount;
    if (tile >= endTile) {
        return;
    }
    bank = gScreen;
    do {
        temp_r5 = tile >> 3;
        temp_r2 = tile & 7;
        if ((temp_r2 == 0) && ((u32) (endTile - tile) >= 8U)) {
            mask = 0xFF;
            tile += 8;
        } else {
            mask = 1 << temp_r2;
            tile += 1;
        }
        temp_r3 = &gOamTilesToFree + (bank << 7);
        temp_r3[temp_r5] &= ~mask;
    } while (tile < endTile);
}
