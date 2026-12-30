/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK gArcadeBilliardsImage;

/* Draws a 1-bit 16x16 pattern (ball, pocket, cue or gauge) at (left, top) with color color into the image of the
 * Billiards arcade machine. */
void ArcadeBilliards_DrawSprite(s32 left, s32 top, u16 *pattern, s32 color) {
    s32 col;
    u8 *dest;
    s32 row;
    s32 y;
    s32 x;
    s32 shift;
    u8 *p;

    dest = *(u8 **) &gArcadeBilliardsImage + (s32) (top << 7) / 4;
    y    = top;
    for (row = 0; row < 16; row++) {
        col = 0;
        do {
            if (pattern[row] & (1 << col)) {
                x = left + col;
                if (x >= 0 && x < 0x80 && y >= 0 && y < 0x80) {
                    p     = dest + (x >> 2);
                    shift = (x & 3) << 1;
                    p[0]  = p[0] & ~(3 << shift);
                    p[0]  = p[0] | (color << shift);
                }
            }
            col++;
        } while (col < 16);
        dest += 0x20;
        y++;
    }
}
