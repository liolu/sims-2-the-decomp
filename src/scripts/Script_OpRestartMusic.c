#include "m2c.h"

M2C_UNK Music_PlayJingle(u8);

/* Script command 0x50: starts music p0 (below 0x2A), even if it is already playing. */
void Script_OpRestartMusic(s32 context, u8 *params) {
    Music_PlayJingle(*params);
}
