/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

void *ScriptGroup_GetActor(s32, u8);
M2C_UNK ScriptSet_RemoveActor(void *, u8, u8);
extern GameWorld *gWorld;

/* Script command 0x01: for actor (p0,p1), p2 = 0 removes it, 1 sets or clears flag mask 1, 2 sets or clears flag
 * mask 4, according to p3. */
void Script_OpSetActorState(void *context, void *params) {
    u8 action;
    u8 groupIndex;
    u8 enable;
    u8 actorIndex;
    CActor *actor;

    groupIndex = M2C_FIELD(params, u8 *, 0);
    actorIndex = M2C_FIELD(params, u8 *, 1);
    if (groupIndex == 0xFF) {
        actor = gWorld->player;
    } else {
        actor = ScriptGroup_GetActor(M2C_FIELD(M2C_FIELD(context, void **, 4), s32 *, 0x28) + (groupIndex * 8), actorIndex);
    }
    if (actor == NULL) {
        return;
    }
    action = M2C_FIELD(params, u8 *, 2);
    enable = M2C_FIELD(params, u8 *, 3);
    switch (action) {
        case 0:
            ScriptSet_RemoveActor(M2C_FIELD(context, void **, 4) + 0x24, actor->unk_8, actor->unk_9);
            return;
        case 1:
            if (enable == 1) {
                actor->flags = (s32) (actor->flags | 1);
            } else {
                actor->flags = (s32) (actor->flags & ~1);
            }
            return;
        case 2:
            if (enable == 1) {
                actor->flags = (s32) (actor->flags | 4);
                return;
            }
            actor->flags = (s32) (actor->flags & ~4);
            return;
    }
}
