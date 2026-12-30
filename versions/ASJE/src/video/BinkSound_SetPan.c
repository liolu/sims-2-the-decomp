/* compiler: 1.2/sp3 */
#include "m2c.h"

M2C_UNK BinkSound_SetVolume(void *, s32);
M2C_UNK SND_SetChannelPan(s32, s32);

/* Sets the pan of a Bink track (pan from 0 to 0x10000, 0x8000 = center); in stereo it adjusts the volume of the
 * two channels. */
void BinkSound_SetPan(void *track, s32 pan) {
    s32 scaledPan;
    s32 clampedPan;

    clampedPan = pan;
    if (clampedPan < 0) {
        clampedPan = 0;
    } else if (clampedPan > 0x10000) {
        clampedPan = 0x10000;
    }
    M2C_FIELD(track, s32 *, 0x80) = clampedPan;
    if (M2C_FIELD(track, s32 *, 0x78) == 1) {
        scaledPan = clampedPan * 0x7F;
        SND_SetChannelPan(1 << M2C_FIELD(track, s32 *, 0x88), (s32) (scaledPan + ((u32) (scaledPan >> 0xF) >> 0x10)) >> 0x10);
        return;
    }
    BinkSound_SetVolume(track, M2C_FIELD(track, s32 *, 0x7C));
}
