/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gArcadeSisyphusImage[];

/* Draws a 1-bit 16x16 pattern (boulder, character or slope) at (destX, destY) with colour color into the Sisyphus
 * machine image. */
void ArcadeSisyphus_DrawSprite(s32 destX, s32 destY, u16 *pattern, u32 color) {
    s32 j;
    s32 i;
    u8 *linePtr;

    linePtr = *(u8 **) gArcadeSisyphusImage + ((destY << 7) / 4);
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            if (pattern[i] & (1 << j)) {
                s32 pixelX = destX + j;
                if (pixelX >= 0 && pixelX < 0x80 && destY >= 0 && destY < 0x80) {
                    s32 sh               = (pixelX & 3) << 1;
                    linePtr[pixelX >> 2] = linePtr[pixelX >> 2] | (color << sh);
                }
            }
        }
        linePtr += 0x20;
        destY++;
    }
}
