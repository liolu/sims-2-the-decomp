#include "m2c.h"

extern M2C_UNK data_027e1eb4;

/* Sets the color color of global light lightIndex. */
void NNS_G3dGlbLightColor(s32 lightIndex, s32 color) {
    *((M2C_UNK *) ((s8 *) &data_027e1eb4 + (lightIndex * 4))) = color | (lightIndex << 0x1E);
}
