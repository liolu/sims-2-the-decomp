#include "m2c.h"

M2C_UNK Music_Play(u8);

/* Script command 0x05: starts music p0 (below 0x2A) if it is not already playing. */
void Script_OpPlayMusic(s32 context, u8 *params) {
    Music_Play(*params);
}
