/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
M2C_UNK ScriptSet_SpawnGroup(s32, u8);
M2C_UNK ScriptSet_RunScript(s32, u8);
s32 Hotel_GetScore(s32);
extern GameState *gState;

/* Script command 0x2B: if the hotel score reaches the u16 p0, runs group p2 and script p3, otherwise p4 and p5. */
void Script_OpIfHotelScoreAtLeast(void *context, void *params) {
    u8 groupId;
    u8 scriptId;
    groupId  = M2C_FIELD(params, u8 *, 4);
    scriptId = M2C_FIELD(params, u8 *, 5);
    if (Hotel_GetScore(((s32) gState) + 0x41F8) >= (s32) M2C_FIELD(params, u16 *, 0)) {
        groupId  = M2C_FIELD(params, u8 *, 2);
        scriptId = M2C_FIELD(params, u8 *, 3);
    }
    ScriptSet_SpawnGroup(M2C_FIELD(context, s32 *, 4) + 0x24, groupId);
    ScriptSet_RunScript(M2C_FIELD(context, s32 *, 4) + 0x24, scriptId);
}
