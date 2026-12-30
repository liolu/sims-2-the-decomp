/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

void Music_ReleaseVoice(u8 a, s32 b);

extern void *gMusicModule;
extern u8 gSoundMixer;

/* Cuts all software voices that belong to the current music module (gMusicModule). */
void Music_CutModuleVoices(void) {
    s32 voiceIndex;
    u8 *ownerPtr;

    voiceIndex = *(u8 *) (&gSoundMixer + 0x10) - 1;
    if (voiceIndex >= 0) {
        ownerPtr = &gSoundMixer + voiceIndex;
        do {
            if (*(u8 *) ((u8 *) gMusicModule + 0x3B) == *(u8 *) (ownerPtr + 0x634)) {
                Music_ReleaseVoice((u8) voiceIndex, 0);
            }
            ownerPtr -= 1;
            voiceIndex -= 1;
        } while (voiceIndex >= 0);
    }
}
