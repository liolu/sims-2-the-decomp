#include "m2c.h"

M2C_UNK ScriptSet_RemoveGroup(s32, u8);

/* Script command 0x0A: removes the actors of group p0; the game loop seems to spare the last one of the group. */
void Script_OpRemoveGroup(void *context, u8 *params) {
    ScriptSet_RemoveGroup(M2C_FIELD(context, s32 *, 4) + 0x24, *params);
}
