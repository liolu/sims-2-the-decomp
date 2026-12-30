/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gArcadeArmadaImage[];

/* Draws a 1-bit 8x5 pattern (pattern, 5 bytes) at (x, y) into the 128x128 2-bit screen of the Space Armada arcade
 * machine, with color color. */
void ArcadeArmada_DrawSprite8(s32 x, s32 y, u8 *pattern, s32 color) {
    s32 b;
    s32 r;
    u8 *dest = *(u8 **) &gArcadeArmadaImage + (y << 7) / 4;

    for (r = 0; r < 5; r++) {
        for (b = 0; b < 8; b++) {
            if (pattern[r] & (1 << b)) {
                s32 c = x + b;
                if (c >= 0 && c < 0x80 && y >= 0 && y < 0x80) {
                    s32 sh       = (c & 3) << 1;
                    dest[c >> 2] = dest[c >> 2] | (color << sh);
                }
            }
        }
        dest += 0x20;
        y++;
    }
}
