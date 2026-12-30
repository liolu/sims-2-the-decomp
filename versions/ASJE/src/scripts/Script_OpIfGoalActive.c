/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
M2C_UNK ScriptSet_SpawnGroup(s32, u8);
M2C_UNK ScriptSet_RunScript(s32, u8);
s32 Goal_IsCompleted(s32, u8);
s32 Goal_IsUnlocked(s32, u8);
extern GameState *gState;

/* Script command 0x30: if goal p0 is unlocked but not completed, runs group p1 and script p2, otherwise p3 and p4. */
void Script_OpIfGoalActive(void *context, void *params) {
    u8 groupId;
    u8 scriptId;

    groupId  = M2C_FIELD(params, u8 *, 3);
    scriptId = M2C_FIELD(params, u8 *, 4);
    if ((Goal_IsUnlocked(((s32) gState) + 0x2F78, M2C_FIELD(params, u8 *, 0)) != 0) &&
        (Goal_IsCompleted(((s32) gState) + 0x2F78, M2C_FIELD(params, u8 *, 0)) == 0)) {
        groupId  = M2C_FIELD(params, u8 *, 1);
        scriptId = M2C_FIELD(params, u8 *, 2);
    }
    ScriptSet_SpawnGroup(M2C_FIELD(context, s32 *, 4) + 0x24, groupId);
    ScriptSet_RunScript(M2C_FIELD(context, s32 *, 4) + 0x24, scriptId);
}
