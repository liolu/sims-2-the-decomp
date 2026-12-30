/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK Music_UpdateVoiceVolume(u8);
extern void *gMusicModule;
extern u8 gMusicPlayers[];
extern u8 gSoftwareVoices[];
extern u8 gSoundMixer[];

/* Recomputes the volume and panning of all active voices of player player (4 = all three players), for example
 * after a change of the master music volume. */
void Music_RefreshSlotVolumes(s32 player) {
    s32 voiceIndex;
    void *module;
    u8 *ownerPtr;
    s32 *voicePtr;

    if (player == 4) {
        voiceIndex = 0;
        do {
            Music_RefreshSlotVolumes(voiceIndex);
            voiceIndex += 1;
        } while (voiceIndex < 3);
        return;
    }
    module = *(void **) (gMusicPlayers + player * 4);
    if (module == NULL) {
        return;
    }
    gMusicModule = module;
    voiceIndex   = (s32) gSoundMixer[0x10] - 1;
    if (voiceIndex < 0) {
        return;
    }
    voicePtr = (s32 *) (gSoftwareVoices + voiceIndex * 0x18);
    ownerPtr = gSoundMixer + voiceIndex;
    do {
        if ((*(u8 *) ((u8 *) gMusicModule + 0x3B) == *(u8 *) (ownerPtr + 0x634)) && (*voicePtr != 0)) {
            Music_UpdateVoiceVolume((u8) voiceIndex);
        }
        ownerPtr -= 1;
        voicePtr -= 6;
        voiceIndex -= 1;
    } while (voiceIndex >= 0);
}
