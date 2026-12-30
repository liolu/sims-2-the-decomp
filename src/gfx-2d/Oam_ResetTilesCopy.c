/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Set(void *, M2C_UNK, M2C_UNK);
extern M2C_UNK gOamTileUse;
extern M2C_UNK gOamTilesToFree;
extern s32 gScreen;

/* Identical copy of Oam_ResetTiles, called only by overlay 9. */
void Oam_ResetTilesCopy(void) {
    Mem_Set((M2C_UNK *) ((s8 *) &gOamTileUse + (gScreen << 7)), 0, 0x80);
    Mem_Set((M2C_UNK *) ((s8 *) &gOamTilesToFree + (gScreen << 7)), 0xFF, 0x80);
}
