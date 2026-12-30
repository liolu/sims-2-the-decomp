/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 gMusicPlayers;
extern s32 gMusicModule;
extern u8 gSoundMixer;
extern u8 gSoftwareVoices;

void Music_UpdateTickLength(u8);
void Music_RefreshSlotVolumes(u8);

/* Resumes paused player player: copies its voices saved at +0xD3C back into the free voices, recomputes tempo and
 * volumes, then sets state +0x28 to 1. */
void Music_ResumeSlot(s32 player) {
    u8 *module;
    s32 voiceIndex;
    s32 saveOffset;
    u8 *ownerPtr;
    u8 *voicePtr;
    s32 channelIndex;
    u8 *savedVoice;

    module = (u8 *) ((s32 *) &gMusicPlayers)[player];
    if (module == NULL) {
        return;
    }
    *(u8 **) &gMusicModule = module;
    if (module[0x28] != 2) {
        return;
    }
    voiceIndex = (&gSoundMixer)[0x10] - 1;
    if (voiceIndex < 0) {
        goto done;
    }
    saveOffset = voiceIndex * 0x18;
    ownerPtr   = &gSoundMixer + voiceIndex;
    voicePtr   = &gSoftwareVoices + saveOffset;
    do {
        if (*(s32 *) (*(u8 **) &gMusicModule + saveOffset + 0xd3c) != 0) {
            if (ownerPtr[0x634] == 3) {
                savedVoice            = *(u8 **) &gMusicModule + 0xd3c + saveOffset;
                ((s32 *) voicePtr)[0] = ((s32 *) savedVoice)[0];
                ((s32 *) voicePtr)[1] = ((s32 *) savedVoice)[1];
                ((s32 *) voicePtr)[2] = ((s32 *) savedVoice)[2];
                ((s32 *) voicePtr)[3] = ((s32 *) savedVoice)[3];
                ((s32 *) voicePtr)[4] = ((s32 *) savedVoice)[4];
                ((s32 *) voicePtr)[5] = ((s32 *) savedVoice)[5];
                ownerPtr[0x634]       = (*(u8 **) &gMusicModule)[0x3b];
            } else {
                channelIndex = (*(u8 **) &gMusicModule)[(voiceIndex << 5) + 0x946];
                if (channelIndex != 0xff) {
                    u8 *channel = *(u8 **) &gMusicModule + channelIndex * 0x24;
                    if (voiceIndex == channel[0x44]) {
                        channel[0x44] = 0xff;
                    }
                    (*(u8 **) &gMusicModule)[(voiceIndex << 5) + 0x946] = 0xff;
                }
            }
            *(s32 *) (*(u8 **) &gMusicModule + saveOffset + 0xd3c) = 0;
        }
        saveOffset -= 0x18;
        ownerPtr -= 1;
        voicePtr -= 0x18;
        voiceIndex -= 1;
    } while (voiceIndex >= 0);
done:
    Music_UpdateTickLength((*(u8 **) &gMusicModule)[0x3b]);
    Music_RefreshSlotVolumes((*(u8 **) &gMusicModule)[0x3b]);
    (*(u8 **) &gMusicModule)[0x28] = 1;
}
