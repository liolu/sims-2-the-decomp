#include "m2c.h"

M2C_UNK Music_SetVolume(u8);

/* Script command 0x07: sets the music volume to p0. */
void Script_OpSetMusicVolume(s32 context, u8 *params) {
    Music_SetVolume(*params);
}
