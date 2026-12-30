/* compiler: 1.2/sp2p3 */
#include "game.h"

extern GameWorld *gWorld;
s32 CControllerManager_HasController(void *a, s32 b, s32 c, u8 d);
void CControllerManager_KillByType(void *a, s32 b, s32 c);
void Actor_PushController(void *a, s32 b, void *c, s32 d);
void ControllerParams_Dtor(void *a);
void CGradualLookAtControllerParams_Ctor(void *a);
void CRunScriptControllerParams_Ctor(void *a);
void CScriptControllerParams_Ctor(void *a);
u8 *ScriptGroup_GetActor(void *a, s32 b);

/* Script command 0x23: turns actor (p0,p1) towards actor (p2,p3), then runs script p4. */
void Script_OpActorLookAtActor(u8 *context, u8 *params) {
    u8 fr[0x80];
    CActor *actor;
    CActor *target;
    u8 groupIndex;
    u8 actorIndex;
    s32 cx;
    u8 *new_var;
    s32 cy;
    s32 cz;
    u8 scriptId;
    s32 *targetPos;
    groupIndex = params[0];
    actorIndex = params[1];
    if (groupIndex == 0xff) {
        ((u8 *) actor) = *((u8 **) &((GameWorld *) gWorld)->player);
    } else {
        ((u8 *) actor) = ScriptGroup_GetActor((*((u8 **) ((*((u8 **) (context + 4))) + 0x28))) + (groupIndex * 8), actorIndex);
    }
    groupIndex = params[2];
    actorIndex = params[3];
    if (groupIndex == 0xff) {
        ((u8 *) target) = *((u8 **) &((GameWorld *) gWorld)->player);
    } else {
        new_var = ScriptGroup_GetActor((*((u8 **) ((*((u8 **) (context + 4))) + 0x28))) + (groupIndex * 8), actorIndex);
        ((u8 *) target) = new_var;
    }
    if (actor == ((void *) 0)) {
        return;
    }
    if (target == ((void *) 0)) {
        return;
    }
    if ((*((u16 *) &actor->type)) == 1) {
        CRunScriptControllerParams_Ctor(fr + 0x18);
        *((u8 *) (fr + 0x29)) = params[4];
        Actor_PushController(actor, 0x30, fr + 0x18, 0);
        CGradualLookAtControllerParams_Ctor(fr + 0x2c);
        targetPos              = (s32 *) &target->pos.x;
        cx                     = targetPos[0];
        *((s32 *) (fr + 0x00)) = cx;
        *((s32 *) (fr + 0x3c)) = cx;
        cy                     = targetPos[1];
        *((s32 *) (fr + 0x04)) = cy;
        *((s32 *) (fr + 0x40)) = cy;
        cz                     = targetPos[2];
        *((s32 *) (fr + 0x08)) = cz;
        *((s32 *) (fr + 0x44)) = cz;
        Actor_PushController(actor, 0x10, fr + 0x2c, 0);
        ControllerParams_Dtor(fr + 0x2c);
        ControllerParams_Dtor(fr + 0x18);
        return;
    }
    CScriptControllerParams_Ctor(fr + 0x5c);
    *((u8 *) (fr + 0x7e))  = 2;
    targetPos              = (s32 *) &target->pos.x;
    cx                     = targetPos[0];
    *((s32 *) (fr + 0x0c)) = cx;
    *((s32 *) (fr + 0x6c)) = cx;
    cy                     = targetPos[1];
    *((s32 *) (fr + 0x10)) = cy;
    *((s32 *) (fr + 0x70)) = cy;
    cz                     = targetPos[2];
    *((s32 *) (fr + 0x14)) = cz;
    *((s32 *) (fr + 0x74)) = cz;
    scriptId               = params[4];
    *((u8 *) (fr + 0x7f))  = scriptId;
    if (CControllerManager_HasController((u8 *) actor + 0xe0, 0x18, 0, scriptId) != 0) {
        CControllerManager_KillByType((u8 *) actor + 0xe0, 0x18, 1);
    }
    Actor_PushController(actor, 0x18, fr + 0x5c, 0);
    ControllerParams_Dtor(fr + 0x5c);
}
