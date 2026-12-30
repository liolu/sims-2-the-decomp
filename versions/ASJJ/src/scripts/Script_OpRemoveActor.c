#include "m2c.h"

M2C_UNK ScriptSet_RemoveActor(s32, u8, u8);

/* Script command 0x00: removes the actor of rank p1 from group p0. */
void Script_OpRemoveActor(void *context, void *params) {
    ScriptSet_RemoveActor(M2C_FIELD(context, s32 *, 4) + 0x24, M2C_FIELD(params, u8 *, 0), M2C_FIELD(params, u8 *, 1));
}
