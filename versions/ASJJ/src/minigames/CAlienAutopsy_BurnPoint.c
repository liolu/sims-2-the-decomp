/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 data_ov000_0214e684;

typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[4];
    u8 e;
} T9;

/* Applies the laser at point (pointX, pointY) with strength strength: a 3x3 brush raises the burn up to 0xC0, the
 * value of a cut pixel, within the body limits. */
void CAlienAutopsy_BurnPoint(CAlienAutopsy *self, s32 pointX, s32 pointY, s32 strength) {
    T9 brush = *(T9 *) &data_ov000_0214e684;
    s32 j;
    s32 k;
    u8 *burnPixel;
    u8 *brushWeights;
    u16 bodySpan;
    u8 oldBurn;
    u32 newBurn;
    s32 yo;

    pointX -= 1;
    pointY -= 1;
    burnPixel    = (u8 *) self + 0x120 + (pointX + (pointY << 8));
    brushWeights = (u8 *) &brush;
    for (j = 0; j < 3; j++) {
        k = 0;
        do {
            if (pointY >= 0 && pointY < 0xC0) {
                bodySpan = ((u16 *) (u8 *) self->bodySpans)[pointY];
                if (pointX >= (s32) (bodySpan >> 8) && pointX < (s32) (bodySpan & 0xFF)) {
                    oldBurn = *burnPixel;
                    newBurn = oldBurn + (((u32) strength * brushWeights[k]) >> 16);
                    if (newBurn < 0xC0) {
                        *burnPixel = (u8) newBurn;
                    } else if (oldBurn < 0xC0) {
                        *burnPixel = 0xC0;
                    }
                }
            }
            k++;
            burnPixel++;
            pointX++;
        } while (k < 3);
        brushWeights += 3;
        burnPixel += 0xFD;
        pointY++;
        pointX -= 3;
    }
}
