/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gSound[];
extern u8 data_02142cf0[];
extern u8 gSoundDeclick[];
extern u8 gSoundMixer[];

s32 SoundVoice_GetHandle(s32 a);
s32 SoundVoice_IsPlaying(void);
void SoundVoice_Stop(s32 a, s32 b);
void SoundMixer_Mix(void);

/* Stops the sound effects using hardware channels 4 and 5, then removes these channels from the free mask for Bink
 * video sound. */
void Sound_ReserveVideoChannels(void) {
    s32 i;
    u8 *voice;
    u16 freeMask;

    gSound[0xb] = gSound[0xb] | 0x80;
    voice       = data_02142cf0;
    for (i = 15; i >= 0; i--) {
        SoundVoice_GetHandle(i);
        if (SoundVoice_IsPlaying() != 0) {
            if ((u8) (voice[0xa] + 0xfc) <= 1) {
                if ((((u32) (voice[0xb] << 31)) >> 31) == 1) {
                    SoundVoice_Stop(SoundVoice_GetHandle(i), 0);
                }
            }
        }
        voice = voice - 0x44;
    }
    freeMask                        = *(u16 *) (gSoundDeclick + 0x54);
    freeMask                        = freeMask & ~0x30;
    *(u16 *) (gSoundDeclick + 0x54) = freeMask;
    if ((gSound[0xb] & 0x80) == 0) {
        return;
    }
    if ((*(volatile u8 *) (gSound + 0xb) & 0x40) != 0) {
        if ((*(u32 *) (gSoundMixer + 0xc) & 0xc) == 0) {
            SoundMixer_Mix();
        }
    }
    gSound[0xb] = gSound[0xb] & ~0xc0;
}
