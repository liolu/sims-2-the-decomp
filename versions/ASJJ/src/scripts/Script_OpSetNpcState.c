#include "m2c.h"

extern s32 gState;

/* Script command 0x36: writes p1 into the state field +0x10 of the record of NPC p0 (table State+0x21E4). */
void Script_OpSetNpcState(s32 context, void *params) {
    M2C_FIELD(((M2C_FIELD(params, u8 *, 0) * 0x2C) + gState), s32 *, 0x21f4) = (s32) M2C_FIELD(params, u8 *, 1);
}
