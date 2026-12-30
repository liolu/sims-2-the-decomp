/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK data_027e1e8c;

/* Sets the direction (x, y, z) of global light lightIndex. */
void NNS_G3dGlbLightVector(s32 lightIndex, s32 x, s32 y, s32 z) {
    *((M2C_UNK *) ((s8 *) &data_027e1e8c + (lightIndex * 4))) =
        (0x3FF & (x >> 3)) | ((0x3FF & (y >> 3)) << 0xA) | ((0x3FF & (z >> 3)) << 0x14) | (lightIndex << 0x1E);
}
