#include "m2c.h"

M2C_UNK Music_Pause();

/* Script command 0x03: pauses the music, no parameter. */
void Script_OpPauseMusic(void) {
    Music_Pause();
}
