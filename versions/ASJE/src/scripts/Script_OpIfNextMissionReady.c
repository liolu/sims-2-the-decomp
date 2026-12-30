/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

M2C_UNK ScriptSet_SpawnGroup(s32, u8);
M2C_UNK ScriptSet_RunScript(s32, u8);
s32 Goal_IsNextReady(s32);
extern GameState *gState;

/* Script command 0x42: if the delay before the next mission has elapsed, runs group p1 and script p2, otherwise p3
 * and p4. */
void Script_OpIfNextMissionReady(void *context, void *params) {
    u8 groupId;
    u8 scriptId;
    groupId  = *(u8 *) ((u8 *) params + 3);
    scriptId = *(u8 *) ((u8 *) params + 4);
    if (Goal_IsNextReady(((s32) gState) + 0x2F78) != 0) {
        groupId  = *(u8 *) ((u8 *) params + 1);
        scriptId = *(u8 *) ((u8 *) params + 2);
    }
    ScriptSet_SpawnGroup(*(s32 *) ((u8 *) context + 4) + 0x24, groupId);
    ScriptSet_RunScript(*(s32 *) ((u8 *) context + 4) + 0x24, scriptId);
}
