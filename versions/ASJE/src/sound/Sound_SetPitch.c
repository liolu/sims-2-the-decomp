/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void SoundVoice_SetPitch(s32 a, s32 b);
void SoundMixer_Mix(void);
extern u8 gSound[];
extern u8 gSoundMixer[];

/* Changes the pitch of a playing sound effect: voiceId = id, frequency = playback frequency in Hz; a negative
 * value plays it backwards. */
void Sound_SetPitch(s32 voiceId, s32 frequency) {
    (((volatile u8 *) gSound)[0xB]) = (((volatile u8 *) gSound)[0xB]) | 0x80;
    SoundVoice_SetPitch(voiceId, frequency);
    if (((((volatile u8 *) gSound)[0xB]) & 0x80) == 0) {
        return;
    }
    if ((((volatile u8 *) gSound)[0xB]) & 0x40) {
        if ((*(s32 *) (gSoundMixer + 0xC) & 0xC) == 0) {
            SoundMixer_Mix();
        }
    }
    (((volatile u8 *) gSound)[0xB]) = (((volatile u8 *) gSound)[0xB]) & ~0xC0;
}
