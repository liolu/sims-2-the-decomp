/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
extern s16 gSinTable[];

/* Computes the 192 line offsets of the heat effect with a sine wave, stronger at the top of the screen, then
 * switches table (+0x306). */
void CHBlankHeatWave_UpdateTable(CHBlankHeatWave *self) {
    s32 i;
    s16 *dst = (s16 *) ((u8 *) self + 6 + ((self->frameCounter & 1) ^ 1) * 0x180);
    for (i = 0; i < 0xc0; i++) {
        s32 j  = (i == 0xbf) ? 0 : i + 1;
        s32 s  = gSinTable[((((j * (j + 0x80) + (self->frameCounter << 7)) << 3) & 0xffff) >> 4) * 2];
        dst[i] = ((0xc0 - j) * s * 2) >> 20;
    }
    self->frameCounter++;
}
