/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *gArcadeArmada;
extern u8 data_0212433c[];
extern u8 data_02124330[];

s32 Random_GetRange(s32, s32);

/* Space Armada arcade: places a wave of 28 invaders (4 rows of 7), resets the enemy counter +0xC3 and picks the
 * animation of each type at random. */
void ArcadeArmada_StartWave(void) {
    s32 frameStep;
    s32 i;
    s32 o;
    u8 *p;
    s32 k;
    u8 *base;
    u8 *tb;
    s32 lo;
    s32 cur;
    u8 *tp;

    base                = gArcadeArmada;
    base[0xc6]          = 8;
    gArcadeArmada[0xc5] = gArcadeArmada[0xc6];
    gArcadeArmada[0xc7] = 1;
    gArcadeArmada[0xc3] = 0x1c;
    gArcadeArmada[0xc8] = 1;
    tp                  = data_0212433c;
    for (i = 0; i < 5; i++) {
        gArcadeArmada[i + 0xce] = Random_GetRange(1, *tp);
        gArcadeArmada[i + 0xc9] = Random_GetRange(0, 2);
        tp++;
        if (gArcadeArmada[i + 0xc9] >= 2) {
            frameStep = -1;
        } else {
            frameStep = 1;
        }
        gArcadeArmada[i + 0xd3] = frameStep;
    }
    p  = base;
    tb = data_02124330;
    for (o = 0, lo = 0x10; o < 4; o++, tb++, lo += 0x10) {
        for (k = 0, cur = 2; k < 7; k++, cur += 0x10) {
            p[2] = tb[0];
            p[0] = cur;
            p[1] = lo;
            p += 4;
        }
    }
}
