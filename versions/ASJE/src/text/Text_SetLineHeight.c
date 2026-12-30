#include "m2c.h"

extern M2C_UNK data_0213db1c;
extern s32 gScreen;

/* Sets the text line height of the current screen to lineHeight pixels (+0x1C of the text state). */
void Text_SetLineHeight(s32 lineHeight) {
    *((M2C_UNK *) ((s8 *) &data_0213db1c + (gScreen * 0x44))) = lineHeight;
}
