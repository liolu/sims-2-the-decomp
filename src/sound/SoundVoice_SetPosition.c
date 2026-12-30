/* compiler: 1.2/sp2p3 */
#include "m2c.h"
void SoundVoice_UpdateVolumePan(u32 a);
extern u8 gSoundVoiceSlots[];

/* Writes the 3D position of valid effect handle at +0x38, or removes 3D mode if arg1 is 0, then recomputes volume
 * and panning. */
void SoundVoice_SetPosition(u32 handle, u32 *arg1) {
    volatile s32 fr[3];
    u8 *voice;
    u8 slot;
    s32 isValid;
    s32 coord;
    if (handle != 0xFFFFFFFFU && (slot = handle, voice = gSoundVoiceSlots + slot * 0x44, slot < 0x10) && *(s32 *) voice != 0 &&
        *(u16 *) (voice + 8) == (handle >> 8) && (((u32) (voice[11] << 25)) >> 26) <= 1) {
        isValid = 1;
    } else {
        isValid = 0;
    }
    if (isValid == 0) {
        return;
    }
    slot  = handle;
    voice = gSoundVoiceSlots + slot * 0x44;
    if (arg1 == 0) {
        voice[0xB] &= ~0x80;
    } else {
        coord                   = arg1[0];
        fr[0]                   = coord;
        *(s32 *) (voice + 0x38) = coord;
        coord                   = arg1[1];
        fr[1]                   = coord;
        *(s32 *) (voice + 0x3c) = coord;
        coord                   = arg1[2];
        fr[2]                   = coord;
        *(s32 *) (voice + 0x40) = coord;
        voice[0xB] |= 0x80;
    }
    SoundVoice_UpdateVolumePan(handle);
}
