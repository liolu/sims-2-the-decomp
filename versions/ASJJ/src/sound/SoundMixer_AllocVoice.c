/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gSoundMixer;
extern u8 gMusicModule;
extern u8 gMusicPool;
extern u8 data_0214299c;
extern u8 gMusicPlayers;

void Music_ReleaseVoice(s32 a, s32 b);

/* Finds a free software voice, otherwise steals the released music voice with the lowest value at +6. Returns its
 * number, or 0xFF if none fits. */
u32 SoundMixer_AllocVoice(s32 a0, s32 a1, s32 a2, u8 *bestVoice) {
    u32 found;
    s32 voiceNo;
    u8 *candidate;
    u8 *cur;
    u32 idx;
    u32 owner;
    u8 *oldg;
    u8 *q;

    voiceNo = (&gSoundMixer)[0x10] - 1;
    oldg    = *(u8 **) &gMusicModule;
    found   = 0xFF;
    while (voiceNo >= 0) {
        owner = *(&gSoundMixer + voiceNo + 0x634);
        if (owner == 5) {
        } else if (owner == 3) {
            found   = voiceNo;
            voiceNo = 0;
        } else {
            q                      = &gMusicPool + owner * 4;
            cur                    = *(u8 **) (q + 8);
            candidate              = cur + 0x93C + (voiceNo << 5);
            *(u8 **) &gMusicModule = cur;
            if ((candidate[0xB] & 2) != 0) {
                if (found == 0xFF || candidate[6] < bestVoice[6]) {
                    found     = voiceNo;
                    bestVoice = candidate;
                }
            }
        }
        voiceNo = voiceNo - 1;
    }
    if (found != 0xFF) {
        q   = &data_0214299c + found;
        idx = *q;
        if (idx != 3) {
            *(u8 **) &gMusicModule = *(u8 **) (&gMusicPlayers + idx * 4);
            Music_ReleaseVoice(found & 0xFF, 0);
            *q = 3;
        }
    }
    *(u8 **) &gMusicModule = oldg;
    return found & 0xFF;
}
