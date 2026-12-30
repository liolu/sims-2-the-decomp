/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 gArcadeBilliardsImage;

/* Draws a small 1-bit 8x5 digit (pattern) at (left, top) with color color into the image of the Billiards arcade
 * machine. */
void ArcadeBilliards_DrawDigit(s32 left, s32 top, u8 *pattern, s32 color) {
    s32 i;
    s32 j;
    s32 x;
    u8 *dest;
    s32 shift;

    dest = (u8 *) gArcadeBilliardsImage + ((top << 7) / 4);
    i    = 0;
    do {
        j = 0;
        do {
            if (((1 << j) & pattern[i]) != 0) {
                x = left + j;
                if (x >= 0 && x < 0x80 && top >= 0 && top < 0x80) {
                    shift = (x & 3) * 2;
                    dest[x >> 2] &= ~(3 << shift);
                    dest[x >> 2] |= color << shift;
                }
            }
            j++;
        } while (j < 8);
        i++;
        dest += 0x20;
        top += 1;
    } while (i < 5);
}
