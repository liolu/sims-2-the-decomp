/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK SoundVoice_SetVolume(M2C_UNK, s32);
M2C_UNK SoundMixer_Mix(s32);
extern M2C_UNK gSound;
extern M2C_UNK gSoundMixer;

/* Changes the volume of a playing sound effect: voiceId = id returned at start, volume = volume clamped to
 * 0..0x40. */
void Sound_SetVolume(M2C_UNK voiceId, s32 volume) {
    s32 mixBusy;
    s32 clamped;

    clamped = volume;
    if (clamped > 0x40) {
        clamped = 0x40;
    }
    if (clamped < 0) {
        clamped = 0;
    }
    M2C_FIELD(&gSound, volatile u8 *, 0xB) = (u8) (M2C_FIELD(&gSound, volatile u8 *, 0xB) | 0x80);
    SoundVoice_SetVolume(voiceId, clamped);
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
