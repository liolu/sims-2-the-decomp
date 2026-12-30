/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u32 data;
    s32 pos;
    s32 f8;
    u16 vol;
    u16 fe;
    s32 f10;
    s32 f14;
} Chan;

typedef struct {
    u8 pad[0x5c];
    s16 l;
    s16 r;
} Mix;

extern Chan gSoftwareVoices[];
extern Mix gSoundDeclick;

/* Cuts software voice voiceNo and keeps its last value in the left and right declick accumulators of the mixer. */
void SoundMixer_CutVoice(s32 voiceNo) {
    u32 vol;
    s32 v;
    Chan *voice;
    u32 sampleData;
    s32 sample;

    voice      = &gSoftwareVoices[voiceNo];
    sampleData = voice->data;
    if (sampleData == 0) {
        return;
    }
    if ((sampleData & 0x80000000) != 0) {
        sample = ((s16 *) (sampleData << 1))[voice->pos >> 16];
        vol    = ((u32) voice->vol << 8) >> 16;
    } else {
        sample = ((s8 *) sampleData)[voice->pos >> 16];
        vol    = voice->vol;
    }
    sample = sample * vol;
    v      = (gSoundDeclick.l + sample) >> 7;
    if (v < -0x8000) {
        gSoundDeclick.l = -0x8000;
    } else if (v >= 0x8000) {
        gSoundDeclick.l = 0x7fff;
    } else {
        gSoundDeclick.l = v;
    }
    v = (gSoundDeclick.r + sample) >> 7;
    if (v < -0x8000) {
        gSoundDeclick.r = -0x8000;
    } else if (v >= 0x8000) {
        gSoundDeclick.r = 0x7fff;
    } else {
        gSoundDeclick.r = v;
    }
    voice->data = 0;
}
