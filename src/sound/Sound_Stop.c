/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK SoundVoice_Stop(M2C_UNK, M2C_UNK);
M2C_UNK SoundMixer_Mix(s32);
extern M2C_UNK gSound;
extern M2C_UNK gSoundMixer;

/* Stops the sound effect with id voiceId (returned at start) and frees its data; does nothing if the id is no
 * longer valid. */
void Sound_Stop(M2C_UNK voiceId) {
    s32 mixBusy;

    M2C_FIELD(&gSound, volatile u8 *, 0xB) = (u8) (M2C_FIELD(&gSound, volatile u8 *, 0xB) | 0x80);
    SoundVoice_Stop(voiceId, 0);
    if (!(M2C_FIELD(&gSound, volatile u8 *, 0xB) & 0x80)) {
        return;
    }
    if (M2C_FIELD(&gSound, volatile u8 *, 0xB) & 0x40) {
        mixBusy = M2C_FIELD(&gSoundMixer, volatile s32 *, 0xC) & 0xC;
        if (mixBusy == 0) {
            SoundMixer_Mix(mixBusy);
        }
    }
    M2C_FIELD(&gSound, volatile u8 *, 0xB) = (u8) (M2C_FIELD(&gSound, volatile u8 *, 0xB) & ~0xC0);
}
