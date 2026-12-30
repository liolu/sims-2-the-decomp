/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK Mem_DmaCopy(M2C_UNK, M2C_UNK, s32, s32, s32);
extern M2C_UNK gBgLayers;
extern s32 gScreen;

/* Copies by DMA tileCount tiles from source to tile tile of layer layer, in 16 or 256 colors. */
void Bg_CopyTiles(s32 layer, u16 tile, u16 tileCount, M2C_UNK source) {
    s32 layerOffset;
    s32 screenLayers;
    u16 tileIndex;
    u16 count;
    layerOffset  = layer * 0x74;
    screenLayers = (gScreen * 0x1D8) + (s32) &gBgLayers + 8;
    count        = tileCount;
    tileIndex    = tile;
    if (((u32) (*(u16 *) (screenLayers + layerOffset) << 0x18) >> 0x1F) == 1) {
        tileIndex *= 2;
        count *= 2;
    }
    Mem_DmaCopy(3, source, M2C_FIELD((screenLayers + layerOffset), s32 *, 0x10) + (tileIndex << 5), count << 5, 0x10);
}
