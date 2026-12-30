/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ScriptSet_SpawnGroup(s32, u8);
M2C_UNK ScriptSet_RunScript(s32, u8);
extern s32 gState;

/* Script command 0x2C: if the byte at State+0x63+p2 is at least the u16 p0, runs group p3 and script p4, otherwise
 * p5 and p6. */
void Script_OpIfStateByte5BAtLeast(void *context, void *params) {
    u8 groupId;
    u8 scriptId;

    groupId  = M2C_FIELD(params, u8 *, 5);
    scriptId = M2C_FIELD(params, u8 *, 6);
    if ((s32) M2C_FIELD((gState + M2C_FIELD(params, u8 *, 2)), u8 *, 0x63) >= (s32) M2C_FIELD(params, u16 *, 0)) {
        groupId  = M2C_FIELD(params, u8 *, 3);
        scriptId = M2C_FIELD(params, u8 *, 4);
    }
    ScriptSet_SpawnGroup(M2C_FIELD(context, s32 *, 4) + 0x24, groupId);
    ScriptSet_RunScript(M2C_FIELD(context, s32 *, 4) + 0x24, scriptId);
}
