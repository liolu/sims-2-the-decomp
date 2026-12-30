/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void SoundMixer_SetVoiceCount(M2C_UNK);
void SoundMixer_Mix(void);

extern M2C_UNK gSound;
extern M2C_UNK gSoundMixer;

/* Sets the number of software voices of the mixer (voiceCount, 0x20 at start), cuts the extra ones and keeps the
 * value at gSound+9. */
void Sound_SetSoftwareVoiceCount(s32 voiceCount) {
    M2C_FIELD(&gSound, volatile u8 *, 0xB) = (u8) (M2C_FIELD(&gSound, volatile u8 *, 0xB) | 0x80);
    SoundMixer_SetVoiceCount(voiceCount);
    if (M2C_FIELD(&gSound, volatile u8 *, 0xB) & 0x80) {
        if ((M2C_FIELD(&gSound, volatile u8 *, 0xB) & 0x40) && !(M2C_FIELD(&gSoundMixer, volatile s32 *, 0xC) & 0xC)) {
            SoundMixer_Mix();
        }
        M2C_FIELD(&gSound, volatile u8 *, 0xB) = (u8) (M2C_FIELD(&gSound, volatile u8 *, 0xB) & ~0xC0);
    }
    M2C_FIELD(&gSound, volatile s8 *, 9) = (s8) voiceCount;
}
