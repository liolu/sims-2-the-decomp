/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *gMusicPlayers[];
extern u8 *gMusicModule;
extern u8 gSoundMixer[];
extern u8 gSoftwareVoices[];

void Music_TickEffects();
void Music_UpdateFade();
void Music_UpdateVoices();
void Music_ProcessRow();
s32 Music_AdvanceOrder();

/* Advances player player by one tick if it is playing (+0x28 = 1): frees finished voices, reads the next row or
 * order, then updates effects, fade and envelopes. */
void Music_TickSlot(s32 player) {
    u8 *module;
    s32 voiceIndex;
    u8 *moduleBytes;
    u8 *voiceState;
    u8 *channel;
    u32 channelIndex;

    module = gMusicPlayers[player];
    if (module == NULL) {
        return;
    }
    gMusicModule = module;
    if (module[0x28] != 1) {
        return;
    }
    voiceIndex = gSoundMixer[0x10] - 1;
    while (voiceIndex >= 0) {
        moduleBytes  = gMusicModule;
        voiceState   = moduleBytes + 0x93C + (voiceIndex << 5);
        channelIndex = voiceState[0xA];
        if (channelIndex != 0xFF && *(s32 *) (gSoftwareVoices + voiceIndex * 0x18) == 0 &&
            moduleBytes[0x3B] == gSoundMixer[voiceIndex + 0x634]) {
            channel = moduleBytes + channelIndex * 0x24;
            if (voiceIndex == channel[0x44]) {
                channel[0x44] = 0xFF;
            }
            voiceState[0xA]                 = 0xFF;
            gSoundMixer[voiceIndex + 0x634] = 3;
        }
        voiceIndex--;
    }
    if (gMusicModule[0x37]-- == 0) {
        gMusicModule[0x37] = 0;
        gMusicModule[0x2A]--;
        if (gMusicModule[0x2A] == 0) {
            gMusicModule[0x2A] = gMusicModule[0x2E];
            if (gMusicModule[0x36]-- == 0) {
                gMusicModule[0x36] = 0;
                if (((u16 *) (gMusicModule + 0x22))[0]-- == 0) {
                    if (Music_AdvanceOrder() == 1) {
                        return;
                    }
                    ((u16 *) (gMusicModule + 0x22))[0]--;
                }
                Music_ProcessRow();
            }
            if (!(gMusicModule[0x2F] & 0x10)) {
                Music_TickEffects();
            }
        } else {
            Music_TickEffects();
        }
    } else {
        Music_TickEffects();
    }
    Music_UpdateFade();
    Music_UpdateVoices();
}
