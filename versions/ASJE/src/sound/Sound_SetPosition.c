/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void SoundVoice_SetPosition(s32 a, s32 b);
void SoundMixer_Mix(void);
extern u8 gSound[];
extern u8 gSoundMixer[];

/* Places a sound effect in the world: voiceId = id returned at start, b = pointer to the x, y, z position, or 0
 * for a non-positional sound. */
void Sound_SetPosition(s32 voiceId, s32 b) {
    (((volatile u8 *) gSound)[0xB]) = (((volatile u8 *) gSound)[0xB]) | 0x80;
    SoundVoice_SetPosition(voiceId, b);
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
