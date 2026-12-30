/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
extern void *gStylus;
M2C_UNK Sound_Play(s32);

/* Finds which of the zoneCount zones (byte x, y corners in corners, zoneWidth zoneWidth x zoneHeight) is touched.
 * Returns its index or -1; playSound = play sound 0x161. */
s32 CCreateASim_HitTest(void *self, s32 zoneCount, u8 *corners, s32 zoneWidth, u16 zoneHeight, u8 playSound) {
    StylusState *stylus;
    s32 i;
    u32 touchX;
    u32 touchY;
    u32 left;
    u32 top;
    u8 *corner;
    s32 inside;
    ((u8 *) stylus) = (u8 *) gStylus;
    if (((u32) (stylus->touching << 27)) >> 31) {
        i = 0;
        if (zoneCount > 0) {
            touchX = stylus->x;
            touchY = stylus->y;
            do {
                corner = corners + i * 2;
                top    = corner[1];
                left   = corners[i * 2];
                if (touchX >= left && (s32) touchX < (s32) (left + zoneWidth) && touchY >= top &&
                    (s32) touchY < (s32) (top + zoneHeight)) {
                    inside = 1;
                } else {
                    inside = 0;
                }
                if (inside != 0) {
                    if (playSound != 0) {
                        Sound_Play(0x161);
                    }
                    return i;
                }
                i++;
            } while (i < zoneCount);
        }
    }
    return -1;
}
