/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_DmaFill(M2C_UNK, M2C_UNK, s32, s32, s32);
extern M2C_UNK gTextLayers;
extern s32 gScreen;

/* Fills map cells firstColumn to lastColumn of row row of the text layer with value value. */
void Text_FillMapRow(s32 firstColumn, s32 row, s32 lastColumn, M2C_UNK value) {
    if (firstColumn > lastColumn) {
        return;
    }
    Mem_DmaFill(3, value, *((M2C_UNK *) ((s8 *) &gTextLayers + (gScreen * 0x44))) + ((firstColumn + (row << 5)) * 2),
                ((lastColumn - firstColumn) + 1) * 2, 0x10);
}
