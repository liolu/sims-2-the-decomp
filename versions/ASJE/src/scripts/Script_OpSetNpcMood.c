/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
void *ScriptGroup_GetActor(s32, s32);
M2C_UNK Npc_SetMood(s32, u8, s32);
extern GameState *gState;
extern GameWorld *gWorld;

/* Script command 0x1C: gives value p2 to the field +0x1A (mood) of the record of NPC (p0,p1). */
void Script_OpSetNpcMood(u8 *context, u8 *params) {
    u8 groupIndex;
    CActor *actor;
    s32 npcTable;
    u8 actorIndex;

    groupIndex = params[0];
    actorIndex = params[1];
    if (groupIndex == 0xFF) {
        actor = gWorld->player;
    } else {
        actor = ScriptGroup_GetActor(*(s32 *) (*(u8 **) (context + 4) + 0x28) + (groupIndex * 8), actorIndex);
    }
    if (actor == NULL) {
        return;
    }
    npcTable = ((s32) gState) + 0x21DC;
    Npc_SetMood((actor->id * 0x2C) + npcTable, params[2], 0);
}
