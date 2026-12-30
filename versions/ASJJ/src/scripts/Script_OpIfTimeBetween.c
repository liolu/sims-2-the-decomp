/* compiler: 1.2/sp2p3 */
#include "game.h"

typedef struct Time {
    s32 h;
    s32 m;
    s32 s;
} Time;
extern GameState *gState;
void ScriptSet_SpawnGroup(void *, u8);
void ScriptSet_RunScript(void *, u8);

/* Script command 0x3B: if the time is between p0:p1 and p2:p3, runs group p4 and script p5, otherwise p6 and p7. */
void Script_OpIfTimeBetween(u8 *context, u8 *params) {
    Time t;
    u8 groupId  = params[6];
    u8 scriptId = params[7];
    s32 now;
    s32 start;
    s32 end;
    s32 endBiased;
    t         = *((Time *) gState->time);
    start     = (params[1] * 60) + (params[0] * 3600);
    now       = (t.m * 60) + (t.h * 3600);
    end       = (params[3] * 60) + (params[2] * 3600);
    endBiased = (s32) (end + 0x80000000);
    if ((((s32) (now + 0x80000000)) >= ((s32) (start + 0x80000000))) && (((s32) (now + 0x80000000)) <= endBiased)) {
        groupId  = params[4];
        scriptId = params[5];
    }
    ScriptSet_SpawnGroup((*((u8 **) (context + 4))) + 0x24, groupId);
    ScriptSet_RunScript((*((u8 **) (context + 4))) + 0x24, scriptId);
}
