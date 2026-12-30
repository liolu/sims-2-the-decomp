/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 SoundVoice_GetHandle(s32);
M2C_UNK SoundVoice_Stop(s32, M2C_UNK);
M2C_UNK SoundMixer_Mix(s32);
extern M2C_UNK gSound;
extern M2C_UNK gSoundMixer;

/* Stops the 16 sound effect slots, leaving the music untouched. Called notably when the map is closed. */
void Sound_StopAll(void) {
    s32 mixBusy;
    s32 slot;

    slot                                   = 0xF;
    M2C_FIELD(&gSound, volatile u8 *, 0xB) = (u8) (M2C_FIELD(&gSound, volatile u8 *, 0xB) | 0x80);
    do {
        SoundVoice_Stop(SoundVoice_GetHandle(slot), 0);
        slot -= 1;
    } while (slot >= 0);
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
