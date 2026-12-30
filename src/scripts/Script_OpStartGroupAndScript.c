/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ScriptSet_SpawnGroup(s32, u8);
M2C_UNK ScriptSet_RunScript(s32, u8);

/* Script command 0x16: spawns group p0 then runs script p1. */
void Script_OpStartGroupAndScript(void *context, void *params) {
    u8 scriptId;

    scriptId = M2C_FIELD(params, u8 *, 1);
    ScriptSet_SpawnGroup(M2C_FIELD(context, s32 *, 4) + 0x24, M2C_FIELD(params, u8 *, 0));
    ScriptSet_RunScript(M2C_FIELD(context, s32 *, 4) + 0x24, scriptId);
}
