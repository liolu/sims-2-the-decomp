/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ScriptSet_SpawnGroup(s32, u8);
M2C_UNK ScriptSet_RunScript(s32, u8);
extern s32 gState;

/* Script command 0x3E: if the collected item counter p0 is at least p1, runs group p2 and script p3, otherwise p4
 * and p5. */
void Script_OpIfCollectibleAtLeast(void *context, void *params) {
    u8 groupId;
    u8 scriptId;

    groupId  = M2C_FIELD(params, u8 *, 4);
    scriptId = M2C_FIELD(params, u8 *, 5);
    if ((u32) M2C_FIELD((gState + M2C_FIELD(params, u8 *, 0)), u8 *, 0x24) >= (u32) M2C_FIELD(params, u8 *, 1)) {
        groupId  = M2C_FIELD(params, u8 *, 2);
        scriptId = M2C_FIELD(params, u8 *, 3);
    }
    ScriptSet_SpawnGroup(M2C_FIELD(context, s32 *, 4) + 0x24, groupId);
    ScriptSet_RunScript(M2C_FIELD(context, s32 *, 4) + 0x24, scriptId);
}
