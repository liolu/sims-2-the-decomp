/* compiler: 1.2/sp2p3 -nointerworking */
#include "classes.h"
#include "m2c.h"
extern void SND_SetChannelVolume(s32 a, s32 b, s32 c);
extern s32 mult64anddiv(s32 a, s32 b, s32 c);

/* Sets the volume of a Bink track (v from 0 to 0x7FFF) on its hardware channels, taking the pan into account in
 * stereo. */
void BinkSound_SetVolume(BinkSoundTrack *track, s32 v) {
    s32 leftVolume;
    if (v < 0) {
        v = 0;
    } else if (v > 0x7fff) {
        v = 0x7fff;
    }
    track->volume = v;
    if ((s32) track->channelCount == 1) {
        v = v * 127 / 0x7fff;
        SND_SetChannelVolume(1 << track->channel0, v, 0);
        return;
    }
    if (track->pan < 0x8000) {
        leftVolume = v;
    } else {
        leftVolume = mult64anddiv(v, track->pan, 0x8000);
    }
    if (track->pan < 0x8000) {
        v = mult64anddiv(v, 0x10000 - track->pan, 0x8000);
    }
    SND_SetChannelVolume(1 << track->channel0, leftVolume * 127 / 0x7fff, 0);
    SND_SetChannelVolume(1 << track->channel1, v * 127 / 0x7fff, 0);
}
