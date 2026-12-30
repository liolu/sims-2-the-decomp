#include "m2c.h"

extern M2C_UNK data_0213d3fc;
extern M2C_UNK data_0213d404;
extern s32 gScreen;

/* Sets the fade of the current screen: layers = affected layers (0x3F whole screen), colorMode = 0 black or 1
 * white. */
void Fade_SetMode(s32 layers, s32 colorMode) {
    *((M2C_UNK *) ((s8 *) &data_0213d404 + (gScreen << 5))) = layers;
    *((M2C_UNK *) ((s8 *) &data_0213d3fc + (gScreen << 5))) = colorMode;
}
