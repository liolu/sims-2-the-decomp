/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_DmaFill(M2C_UNK, M2C_UNK, s32, s32, s32);
extern M2C_UNK gTextLayers;
extern s32 gScreen;

/* Clears map cells firstColumn to lastColumn of row row of the text layer. */
void Text_ClearMapRow(s32 firstColumn, s32 row, s32 lastColumn) {
    if (firstColumn > lastColumn) {
        return;
    }
    Mem_DmaFill(3, 0, *((M2C_UNK *) ((s8 *) &gTextLayers + (gScreen * 0x44))) + ((firstColumn + (row << 5)) * 2),
                ((lastColumn - firstColumn) + 1) * 2, 0x10);
}
