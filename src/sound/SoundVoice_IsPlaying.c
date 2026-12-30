#include "m2c.h"

extern u8 gSoundVoiceSlots;

/* Returns 1 if id handle still refers to the same loaded, not stopped sound in the 16 slots, else 0. */
s32 SoundVoice_IsPlaying(u32 handle) {
    u8 *voice;
    if (handle != 0xFFFFFFFFU) {
        voice = (u8 *) &gSoundVoiceSlots + (handle & 0xFF) * 68;
        if ((handle & 0xFF) < 16U && *(s32 *) voice != 0 && *(u16 *) (voice + 8) == (handle >> 8) &&
            ((u32) (*(u8 *) (voice + 11) << 25) >> 26) <= 1U) {
            return 1;
        }
    }
    return 0;
}
