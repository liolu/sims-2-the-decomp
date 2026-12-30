/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Music_SetCallback(s32);
M2C_UNK SoundMixer_Mix(s32);
extern M2C_UNK gMusicCallbacks;
extern M2C_UNK gSound;
extern M2C_UNK gSoundMixer;

/* Selects the music player callback in the gMusicCallbacks table by index; the music mini-game restores index 0 on
 * exit. */
void Music_SelectCallback(s32 index) {
    s32 mixerBusy;

    M2C_FIELD(&gSound, volatile u8 *, 0xB) = (u8) (M2C_FIELD(&gSound, volatile u8 *, 0xB) | 0x80);
    Music_SetCallback(*((M2C_UNK *) ((s8 *) &gMusicCallbacks + (index * 4))));
    if (!(M2C_FIELD(&gSound, volatile u8 *, 0xB) & 0x80)) {
        return;
    }
    if (M2C_FIELD(&gSound, volatile u8 *, 0xB) & 0x40) {
        mixerBusy = M2C_FIELD(&gSoundMixer, volatile s32 *, 0xC) & 0xC;
        if (mixerBusy == 0) {
            SoundMixer_Mix(mixerBusy);
        }
    }
    M2C_FIELD(&gSound, volatile u8 *, 0xB) = (u8) (M2C_FIELD(&gSound, volatile u8 *, 0xB) & ~0xC0);
}
