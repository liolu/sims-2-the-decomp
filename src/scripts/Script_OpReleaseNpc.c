/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
M2C_UNK CControllerManager_KillByType(void *, M2C_UNK, M2C_UNK);
s32 CControllerManager_HasController(void *, M2C_UNK, M2C_UNK);
M2C_UNK Actor_AddController(void *, M2C_UNK, M2C_UNK *, M2C_UNK);
M2C_UNK ControllerParams_Dtor(M2C_UNK *);
M2C_UNK CNPCControllerParams_Ctor(M2C_UNK *);
void *ScriptGroup_GetActor(s32, s32);
extern GameWorld *gWorld;

/* Script command 0x1D: removes the script controller from actor (p0,p1) and gives an NPC back its normal
 * controller (5). */
void Script_OpReleaseNpc(void *context, void *params) {
    u8 npcParams[0x20];
    u8 actorIndex;
    u8 groupIndex;
    CActor *actor;
    groupIndex = ((u8 *) params)[0];
    actorIndex = ((u8 *) params)[1];
    if (groupIndex == 0xFF) {
        actor = gWorld->player;
    } else {
        actor = ScriptGroup_GetActor(*(s32 *) ((u8 *) *(void **) ((u8 *) context + 4) + 0x28) + (groupIndex * 8), actorIndex);
    }
    if (actor == NULL) {
        return;
    }
    if (CControllerManager_HasController((u8 *) actor + 0xE0, 0x18, 0) != 0) {
        CControllerManager_KillByType((u8 *) actor + 0xE0, 0x18, 1);
    }
    if (actor->type != 2) {
        return;
    }
    if (CControllerManager_HasController((u8 *) actor + 0xE0, 5, 0) != 0) {
        return;
    }
    CNPCControllerParams_Ctor((M2C_UNK *) npcParams);
    Actor_AddController(actor, 5, (M2C_UNK *) npcParams, 0);
    ControllerParams_Dtor((M2C_UNK *) npcParams);
}
