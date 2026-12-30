#include "m2c.h"

M2C_UNK Music_Resume();

/* Script command 0x04: resumes the paused music, no parameter. */
void Script_OpResumeMusic(void) {
    Music_Resume();
}
