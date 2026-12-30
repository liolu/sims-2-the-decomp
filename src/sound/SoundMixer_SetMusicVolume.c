#include "m2c.h"

M2C_UNK Music_RefreshSlotVolumes(M2C_UNK);
extern M2C_UNK gSoundMixer;

/* Writes the master music volume at gSoundMixer+0x664 then recomputes the volume of the three players. */
void SoundMixer_SetMusicVolume(s8 arg0) {
    M2C_FIELD(&gSoundMixer, s8 *, 0x664) = arg0;
    Music_RefreshSlotVolumes(4);
}
