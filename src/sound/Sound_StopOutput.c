/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK SoundMixer_Mix(s32);
M2C_UNK SoundMixer_Stop();
extern M2C_UNK gSound;
extern M2C_UNK gSoundMixer;

/* Stops the mixer output if sound is initialised; called before a long access, for example to the save chip. */
void Sound_StopOutput(void) {
    s32 mixBusy;

    if (M2C_FIELD(&gSound, volatile u8 *, 0) != 1) {
        return;
    }
    M2C_FIELD(&gSound, volatile u8 *, 0xB) = (u8) (M2C_FIELD(&gSound, volatile u8 *, 0xB) | 0x80);
    SoundMixer_Stop();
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
