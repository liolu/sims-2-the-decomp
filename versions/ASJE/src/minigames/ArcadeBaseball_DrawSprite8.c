/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gArcadeBaseballImage;

/* Draws a 1-bit pattern of 16 pixels on 8 lines (pattern) at (left, top) with color color into the image of the
 * Baseball arcade machine. */
void ArcadeBaseball_DrawSprite8(s32 left, s32 top, u16 *pattern, s32 color) {
    s32 x;
    s32 k;
    s32 i;
    u8 *row;

    row = *(u8 **) &gArcadeBaseballImage;
    row = row + ((top << 7) / 4);
    for (i = 0; i < 8; i++) {
        for (k = 0; k < 16; k++) {
            if ((pattern[i] & (1 << k)) != 0) {
                x = left + k;
                if (x >= 0 && x < 0x80 && top >= 0 && top < 0x80) {
                    row[x >> 2] = row[x >> 2] | (color << ((x & 3) << 1));
                }
            }
        }
        row += 0x20;
        top++;
    }
}
