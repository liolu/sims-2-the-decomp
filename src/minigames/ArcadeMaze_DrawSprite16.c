/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK gArcadeMazeImage;

/* Draws a 1-bit 16x16 pattern (pattern, 16 u16 rows) at (destX, destY) into the 128x128 2-bit screen of the
 * machine, with colour color (0 to 3). */
void ArcadeMaze_DrawSprite16(s32 destX, s32 destY, u16 *pattern, s32 color) {
    s32 col;
    u8 *linePtr;
    s32 line;
    s32 pixelY;
    s32 pixelX;
    s32 bitShift;
    u8 *pixelByte;

    linePtr = *(u8 **) &gArcadeMazeImage + (s32) (destY << 7) / 4;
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
