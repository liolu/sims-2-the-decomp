/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Text_DrawString(M2C_UNK, s32, s32, u8 *);
s32 Text_MeasureWidth(u8 *);
extern M2C_UNK data_0213dc48;
extern s32 gScreen;

/* Draws string string on one line at pixel (posX, posY) using tiles from firstTile. align: 1 centred, 2 right, 4
 * vertically centred, 8 bottom. */
void Text_DrawLine(M2C_UNK firstTile, s32 posX, s32 posY, u8 *string, s32 align) {
    s32 top;
    s32 left;
    u32 textWidth;
    u32 temp_r0_2;
    u8 lineHeight;
    u8 fullHeight;

    left = posX;
    top  = posY;
    if (align == 1) {
        textWidth = Text_MeasureWidth(string) + 1;
        left -= (s32) (textWidth + (textWidth >> 0x1F)) >> 1;
    } else if (align == 2) {
        left -= Text_MeasureWidth(string);
    }
    if (align == 4) {
        lineHeight = 0;
        if (*string != 0) {
            lineHeight = M2C_FIELD(*((M2C_UNK *) ((s8 *) &data_0213dc48 + (gScreen * 0x44))), u8 *, 8);
        }
        temp_r0_2 = lineHeight + 1;
        top -= (s32) (temp_r0_2 + (temp_r0_2 >> 0x1F)) >> 1;
    } else if (align == 8) {
        fullHeight = 0;
        if (*string != 0) {
            fullHeight = M2C_FIELD(*((M2C_UNK *) ((s8 *) &data_0213dc48 + (gScreen * 0x44))), u8 *, 8);
        }
        top -= fullHeight;
    }
    Text_DrawString(firstTile, left, top, string);
}
