/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Music_ResumeSlot(M2C_UNK);
M2C_UNK SoundMixer_Mix(s32);
extern M2C_UNK gSound;
extern M2C_UNK gSoundMixer;

/* Resumes the paused main music (player 0) and clears bit 1 of gSound+0xB; no effect if the lock bit 0x20 is set. */
s32 Music_Resume(void) {
    s32 locked;
    s32 mixerBusy;

    locked = M2C_FIELD(&gSound, volatile u8 *, 0xB) & 0x20;
    if (locked != 0) {
        return locked;
    }
    M2C_FIELD(&gSound, volatile u8 *, 0xB) = (u8) (M2C_FIELD(&gSound, volatile u8 *, 0xB) | 0x80);
    Music_ResumeSlot(0);
    M2C_FIELD(&gSound, volatile u8 *, 0xB) = (u8) (M2C_FIELD(&gSound, volatile u8 *, 0xB) & ~1);
    if (!(M2C_FIELD(&gSound, volatile u8 *, 0xB) & 0x80)) {
        return (s32) &gSound;
    }
    if (M2C_FIELD(&gSound, volatile u8 *, 0xB) & 0x40) {
        mixerBusy = M2C_FIELD(&gSoundMixer, volatile s32 *, 0xC) & 0xC;
        if (mixerBusy == 0) {
            SoundMixer_Mix(mixerBusy);
        }
    }
    M2C_FIELD(&gSound, volatile u8 *, 0xB) = (u8) (M2C_FIELD(&gSound, volatile u8 *, 0xB) & ~0xC0);
    return (s32) &gSound;
}
