/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Set(void *, M2C_UNK, M2C_UNK);
extern M2C_UNK gOamTileUse;
extern M2C_UNK gOamTilesToFree;
extern s32 gScreen;

/* At startup, marks all sprite tiles of both screens as free. */
void Oam_InitTiles(void) {
    Mem_Set((M2C_UNK *) ((s8 *) &gOamTileUse + (gScreen << 7)), 0, 0x80);
    Mem_Set((M2C_UNK *) ((s8 *) &gOamTilesToFree + (gScreen << 7)), 0xFF, 0x80);
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    Mem_Set((M2C_UNK *) ((s8 *) &gOamTileUse + (gScreen << 7)), 0, 0x80);
    Mem_Set((M2C_UNK *) ((s8 *) &gOamTilesToFree + (gScreen << 7)), 0xFF, 0x80);
    if (gScreen == 0) {
        gScreen = 1;
        return;
    }
    gScreen = 0;
}
