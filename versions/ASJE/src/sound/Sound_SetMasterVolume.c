/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void SoundMixer_SetSfxVolume(s32 a);
void SoundMixer_Mix(void);
extern u8 gSound[];
extern u8 gSoundMixer[];

/* Sets the master volume of sound effects (a, 0 to 0x7F) and updates the 16 slots; used by the options slider. */
void Sound_SetMasterVolume(s32 a) {
    (((volatile u8 *) gSound)[0xB]) = (((volatile u8 *) gSound)[0xB]) | 0x80;
    SoundMixer_SetSfxVolume(a);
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
