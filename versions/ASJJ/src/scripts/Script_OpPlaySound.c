#include "m2c.h"

M2C_UNK Sound_Play(u8);

/* Script command 0x06: plays sound effect number p0. */
void Script_OpPlaySound(s32 context, u8 *params) {
    Sound_Play(*params);
}
