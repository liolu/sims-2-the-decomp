/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ScriptSet_SpawnGroup(s32, u8);
M2C_UNK ScriptSet_RunScript(s32, u8);
s32 State_GetFlag(s32, u8);
extern s32 gState;

/* Script command 0x31: combines flags p0 and p2 according to p1 (0 and, 1 or, 2 neither, 3 different), then runs
 * p3/p4 or p5/p6. */
void Script_OpIfFlagsCombined(void *context, void *params) {
    s32 secondFlag;
    s32 firstFlag;
    s32 notSecond;
    s32 result;
    u8 temp_r1;
    u8 groupId;
    u8 scriptId;

    firstFlag  = State_GetFlag(gState, M2C_FIELD(params, u8 *, 0));
    secondFlag = State_GetFlag(gState, M2C_FIELD(params, u8 *, 2));
    temp_r1    = M2C_FIELD(params, u8 *, 1);
    result     = 0;
    switch (temp_r1) {
        default:
            break;
        case 0:
            result = firstFlag & secondFlag;
            break;
        case 1:
            result = firstFlag | secondFlag;
            break;
        case 2:
            if (firstFlag == 0) {
                result = 1;
            }
            if (secondFlag == 0) {
                notSecond = 1;
            } else {
                notSecond = 0;
            }
            result &= notSecond;
            break;
        case 3:
            result = firstFlag ^ secondFlag;
            break;
    }
    groupId  = M2C_FIELD(params, u8 *, 5);
    scriptId = M2C_FIELD(params, u8 *, 6);
    if (result == 1) {
        groupId  = M2C_FIELD(params, u8 *, 3);
        scriptId = M2C_FIELD(params, u8 *, 4);
    }
    ScriptSet_SpawnGroup(M2C_FIELD(context, s32 *, 4) + 0x24, groupId);
    ScriptSet_RunScript(M2C_FIELD(context, s32 *, 4) + 0x24, scriptId);
}
