/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 gArcadePieImage;

/* Draws a small 1-bit 8x5 digit (pattern) at (destX, destY) with colour color into the Pie Factory image,
 * replacing pixels. */
void ArcadePie_DrawDigit(s32 destX, s32 destY, u8 *pattern, s32 color) {
    s32 i;
    s32 j;
    s32 pixelX;
    u8 *linePtr;
    s32 bitShift;

    linePtr = (u8 *) gArcadePieImage + ((destY << 7) / 4);
    i       = 0;
    do {
        j = 0;
        do {
            if (((1 << j) & pattern[i]) != 0) {
                pixelX = destX + j;
                if (pixelX >= 0 && pixelX < 0x80 && destY >= 0 && destY < 0x80) {
                    bitShift = (pixelX & 3) * 2;
                    linePtr[pixelX >> 2] &= ~(3 << bitShift);
                    linePtr[pixelX >> 2] |= color << bitShift;
                }
            }
            j++;
        } while (j < 8);
        i++;
        linePtr += 0x20;
        destY += 1;
    } while (i < 5);
}
