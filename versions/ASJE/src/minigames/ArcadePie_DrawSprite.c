/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK gArcadePieImage;

/* Draws a 1-bit 16x16 pattern (pattern) at (destX, destY) with colour color into the Pie Factory image, replacing
 * pixels. */
void ArcadePie_DrawSprite(s32 destX, s32 destY, u16 *pattern, s32 color) {
    s32 col;
    u8 *linePtr;
    s32 line;
    s32 pixelY;
    s32 pixelX;
    s32 bitShift;
    u8 *pixelByte;

    linePtr = *(u8 **) &gArcadePieImage + (s32) (destY << 7) / 4;
    pixelY  = destY;
    for (line = 0; line < 16; line++) {
        col = 0;
        do {
            if (pattern[line] & (1 << col)) {
                pixelX = destX + col;
                if (pixelX >= 0 && pixelX < 0x80 && pixelY >= 0 && pixelY < 0x80) {
                    pixelByte    = linePtr + (pixelX >> 2);
                    bitShift     = (pixelX & 3) << 1;
                    pixelByte[0] = pixelByte[0] & ~(3 << bitShift);
                    pixelByte[0] = pixelByte[0] | (color << bitShift);
                }
            }
            col++;
        } while (col < 16);
        linePtr += 0x20;
        pixelY++;
    }
}
