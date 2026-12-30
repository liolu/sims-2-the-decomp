/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gArcadeBaseballImage[];

/* Draws a 1-bit 16x16 pattern (pattern) at (x, y) with color color into the image of the Baseball arcade machine;
 * used for the player. */
void ArcadeBaseball_DrawSprite16(s32 x, s32 y, u16 *pattern, u32 color) {
    s32 j;
    s32 i;
    u8 *dest;

    dest = *(u8 **) gArcadeBaseballImage + ((y << 7) / 4);
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            if (pattern[i] & (1 << j)) {
                s32 xx = x + j;
                if (xx >= 0 && xx < 0x80 && y >= 0 && y < 0x80) {
                    s32 sh        = (xx & 3) << 1;
                    dest[xx >> 2] = dest[xx >> 2] | (color << sh);
                }
            }
        }
        dest += 0x20;
        y++;
    }
}
