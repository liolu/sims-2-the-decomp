/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern void *gMusicModule;
extern u8 gMusicPlayers;
extern u8 gSoftwareVoices;
extern u8 gSoundMixer;

/* Pauses player player: saves its active voices at +0xD3C, releases them for other sounds and sets state +0x28 to
 * 2. */
void Music_PauseSlot(s32 player) {
    s32 voiceIndex;
    s32 saveOffset;
    u8 *module;
    u8 *mixer;
    u8 *ownerPtr;
    u8 *voicePtr;
    u8 *modulePtr;

    module = ((u8 **) &gMusicPlayers)[player];
    if (module == NULL) {
        return;
    }
    gMusicModule = module;
    if (module[0x28] != 1) {
        return;
    }
    mixer      = &gSoundMixer;
    voiceIndex = mixer[0x10] - 1;
    if (voiceIndex >= 0) {
        saveOffset = voiceIndex * 0x18;
        ownerPtr   = mixer + voiceIndex;
        voicePtr   = &gSoftwareVoices + saveOffset;
        do {
            *(s32 *) ((u8 *) gMusicModule + saveOffset + 0xd3c) = 0;
            modulePtr                                           = (u8 *) gMusicModule;
            if (modulePtr[0x3b] == ownerPtr[0x634]) {
                if (*(s32 *) voicePtr != 0) {
                    u8 *dst               = modulePtr + 0xd3c + saveOffset;
                    *(s32 *) dst          = *(s32 *) voicePtr;
                    *(s32 *) (dst + 4)    = *(s32 *) (voicePtr + 4);
                    *(s32 *) (dst + 8)    = *(s32 *) (voicePtr + 8);
                    *(s32 *) (dst + 0xc)  = *(s32 *) (voicePtr + 0xc);
                    *(s32 *) (dst + 0x10) = *(s32 *) (voicePtr + 0x10);
                    *(s32 *) (dst + 0x14) = *(s32 *) (voicePtr + 0x14);
                    *(s32 *) voicePtr     = 0;
                }
                ownerPtr[0x634] = 3;
            }
            saveOffset -= 0x18;
            ownerPtr -= 1;
            voicePtr -= 0x18;
            voiceIndex -= 1;
        } while (voiceIndex >= 0);
    }
    ((u8 *) gMusicModule)[0x28] = 2;
}
