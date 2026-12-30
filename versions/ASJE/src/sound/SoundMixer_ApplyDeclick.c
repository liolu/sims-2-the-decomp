/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    u8 pad[0x5c];
    s16 x;
    s16 y;
} G;
extern G gSoundDeclick;
extern u8 gSoundMixer[];

/* Adds to stereo buffer mixBuffer (sampleCount samples) what is left of the cut voices, decaying at each sample,
 * to avoid clicks. */
void SoundMixer_ApplyDeclick(s16 *mixBuffer, s32 sampleCount) {
    s32 i;
    s32 mixed;
    s32 decayLeft;
    s32 decayRight;

    decayLeft  = gSoundDeclick.x / 32;
    decayRight = gSoundDeclick.y / 32;
    for (i = sampleCount; i > 0; i--) {
        gSoundDeclick.x -= decayLeft;
        gSoundDeclick.y -= decayRight;
        mixed = mixBuffer[0] + gSoundDeclick.x;
        if (mixed > 0x7fff) {
            mixed = 0x7fff;
        } else if (mixed < -0x8000) {
            mixed = -0x8000;
        }
        mixBuffer[0] = mixed;
        mixed        = mixBuffer[0x800] + gSoundDeclick.y;
        if (mixed > 0x7fff) {
            mixed = 0x7fff;
        } else if (mixed < -0x8000) {
            mixed = -0x8000;
        }
        mixBuffer[0x800] = mixed;
        mixBuffer++;
    }
    if (sampleCount == 0x20) {
        *(u32 *) (gSoundMixer + 0x65c) = 0;
    }
}
