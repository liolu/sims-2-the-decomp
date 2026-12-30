/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK ScriptSet_SpawnGroup(s32, u8);
M2C_UNK ScriptSet_RunScript(s32, u8);
s32 State_IsRoomBuilt(s32, u8);
extern s32 gState;

/* Script command 0x2D: if room p0 is built, runs group p1 and script p2, otherwise p3 and p4. */
void Script_OpIfRoomBuilt(void *context, void *params) {
    u8 groupId;
    u8 scriptId;
    scriptId = M2C_FIELD(params, u8 *, 4);
    groupId  = M2C_FIELD(params, u8 *, 3);
    if (State_IsRoomBuilt(gState, M2C_FIELD(params, u8 *, 0)) != 0) {
        groupId  = M2C_FIELD(params, u8 *, 1);
        scriptId = M2C_FIELD(params, u8 *, 2);
    }
    ScriptSet_SpawnGroup(M2C_FIELD(context, s32 *, 4) + 0x24, groupId);
    ScriptSet_RunScript(M2C_FIELD(context, s32 *, 4) + 0x24, scriptId);
}
