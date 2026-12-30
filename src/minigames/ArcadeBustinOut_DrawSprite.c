/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gArcadeBustinOutImage;

/* Draws a 1-bit 16x8 pattern (brick, paddle or ball) at (destX, destY) with colour color into the Bustin' Out
 * image. */
void ArcadeBustinOut_DrawSprite(s32 destX, s32 destY, u16 *pattern, s32 color) {
    s32 pixelX;
    s32 k;
    s32 line;
    u8 *linePtr;

    linePtr = *(u8 **) &gArcadeBustinOutImage;
    linePtr = linePtr + ((destY << 7) / 4);
    for (line = 0; line < 8; line++) {
        for (k = 0; k < 16; k++) {
            if ((pattern[line] & (1 << k)) != 0) {
                pixelX = destX + k;
                if (pixelX >= 0 && pixelX < 0x80 && destY >= 0 && destY < 0x80) {
                    linePtr[pixelX >> 2] = linePtr[pixelX >> 2] | (color << ((pixelX & 3) << 1));
                }
            }
        }
        linePtr += 0x20;
        destY++;
    }
}
