/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void ScriptSet_SpawnGroup(void *, u8);
extern void ScriptSet_RunScript(void *, u8);

typedef struct {
    u8 pad[0x28];
    u16 ids[(0x215c - 0x28) / 2];
    s32 count;
} World;

extern World *gState;

typedef struct {
    s32 pad;
    u8 *p;
} Obj;

typedef struct {
    u8 id;
    u8 a1;
    u8 b1;
    u8 a2;
    u8 b2;
} E;

/* Script command 0x46: if item p0 is in the pockets, runs group p1 and script p2, otherwise p3 and p4. */
void Script_OpIfHasItem(Obj *context, E *params) {
    u8 groupId;
    s32 found;
    s32 i;
    World *state;
    u8 scriptId;

    found    = 0;
    state    = gState;
    groupId  = params->a2;
    scriptId = params->b2;
    for (i = 0; i < state->count; i++) {
        if (params->id == state->ids[i]) {
            found = 1;
            break;
        }
    }
    if (found == 1) {
        groupId  = params->a1;
        scriptId = params->b1;
    }
    ScriptSet_SpawnGroup(context->p + 0x24, groupId);
    ScriptSet_RunScript(context->p + 0x24, scriptId);
}
