/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gArcadeSisyphusImage[];

/* Draws a small 1-bit 8x5 digit (bits rows) at (x, y) with colour val into the Sisyphus machine image. */
void ArcadeSisyphus_DrawDigit(s32 x, s32 y, u8 *bits, s32 val) {
    s32 b;
    s32 line;
    u8 *linePtr = *(u8 **) &gArcadeSisyphusImage + (y << 7) / 4;

    for (line = 0; line < 5; line++) {
        for (b = 0; b < 8; b++) {
            if (bits[line] & (1 << b)) {
                s32 pixelX = x + b;
                if (pixelX >= 0 && pixelX < 0x80 && y >= 0 && y < 0x80) {
                    s32 sh               = (pixelX & 3) << 1;
                    linePtr[pixelX >> 2] = linePtr[pixelX >> 2] | (val << sh);
                }
            }
        }
        linePtr += 0x20;
        y++;
    }
}
