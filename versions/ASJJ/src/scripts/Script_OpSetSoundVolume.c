#include "m2c.h"

M2C_UNK Sound_SetMasterVolume(u8);

/* Script command 0x08: sets the sound effect volume to p0. */
void Script_OpSetSoundVolume(s32 context, u8 *params) {
    Sound_SetMasterVolume(*params);
}
