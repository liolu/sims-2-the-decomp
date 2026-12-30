/* compiler: 1.2/sp2p3 -O4,s */
#include "m2c.h"

M2C_UNK SoundVoice_UpdateVolumePan(s32);
extern M2C_UNK gSoundMixer;

/* Writes the master effects volume at gSoundMixer+0x665 then recomputes the volume of the 16 slots. */
void SoundMixer_SetSfxVolume(s8 arg0) {
    s32 slot;

    slot                                 = 0xF;
    M2C_FIELD(&gSoundMixer, s8 *, 0x665) = arg0;
    do {
        SoundVoice_UpdateVolumePan(slot | (M2C_FIELD(((slot * 0x44) + (s32) &gSoundMixer), u16 *, 0xB4) << 8));
        slot -= 1;
    } while (slot >= 0);
}
