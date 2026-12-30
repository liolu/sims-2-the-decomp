/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
#include "m2c.h"

extern u8 data_02142810[];
extern u8 gSoundMixer[];
extern u8 gMusicPool[];

void SoundVoice_Stop(s32 a, s32 b);
void SoundMixer_CutVoice(u8 a);

/* Sets the number of mixed software voices (voiceCount) and cuts the effects and music notes that used the removed
 * voices. */
void SoundMixer_SetVoiceCount(u8 voiceCount) {
    s32 i;
    u8 *slot;
    u8 *p;
    s32 offset;
    s32 j;

    slot = data_02142810;
    for (i = 15; i >= 0; i--) {
        if (*(u32 *) slot != 0) {
            if ((((u32) (slot[0xb] << 31)) >> 31) == 0) {
                if (slot[0xa] >= voiceCount) {
                    SoundVoice_Stop(i | (*(u16 *) (gSoundMixer + i * 0x44 + 0xb4) << 8), 0);
                }
            }
        }
        slot = slot - 0x44;
    }
    j = voiceCount;
    if (j < gSoundMixer[0x10]) {
        p      = gSoundMixer + j;
        offset = j << 5;
        do {
            u8 idx = p[0x634];
            if (idx < 3) {
                u8 *base = *(u8 **) (gMusicPool + idx * 4 + 8);
                u8 *s    = base + 0x93c + offset;
                u8 k     = s[0xa];
                if (k != 0xff) {
                    u8 *t = base + k * 0x24;
                    if (j == t[0x44]) {
                        t[0x44] = 0xff;
                    }
                }
                s[0xa] = 0xff;
            }
            p[0x634] = 3;
            SoundMixer_CutVoice(j);
            j++;
            p++;
            offset += 0x20;
        } while (j < gSoundMixer[0x10]);
    }
    gSoundMixer[0x10] = voiceCount;
    gSoundMixer[0x11] = voiceCount;
}
