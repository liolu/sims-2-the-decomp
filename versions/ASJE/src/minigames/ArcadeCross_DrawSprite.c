/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_0213e584;

/* Draws a 1-bit 16x8 pattern (pattern) at (destX, destY) with colour color (0 to 3) into the 128x128 image of the
 * mode 9 machine. */
void ArcadeCross_DrawSprite(s32 destX, s32 destY, u16 *pattern, s32 color) {
    s32 pixelX;
    s32 k;
    s32 line;
    u8 *linePtr;

    linePtr = *(u8 **) &data_0213e584;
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
