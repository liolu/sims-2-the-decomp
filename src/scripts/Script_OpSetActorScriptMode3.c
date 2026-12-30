/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
typedef struct T {
    u8 pad[0x22];
    u8 b22;
    u8 pad23[0x28 - 0x23];
} T;
extern GameWorld *gWorld;
u8 *ScriptGroup_GetActor(void *, s32);
void *CScriptControllerParams_Ctor(void *);
s32 CControllerManager_HasController(void *, s32, s32);
void CControllerManager_KillByType(void *, s32, s32);
void Actor_PushController(void *, s32, T *, s32);
void ControllerParams_Dtor(void *);

/* Script command 0x1E: replaces the script controller (0x18) of actor (p0,p1) with mode 3; exact role unknown. */
void Script_OpSetActorScriptMode3(u8 *context, u8 *params) {
    T t;
    CActor *actor;
    u8 groupIndex = params[0];
    u8 actorIndex = params[1];
    if (groupIndex == 0xff) {
        actor = gWorld->player;
    } else {
        ((u8 *) actor) = ScriptGroup_GetActor(*(u8 **) (*(u8 **) (context + 4) + 0x28) + groupIndex * 8, actorIndex);
    }
    if (actor == NULL) {
        return;
    }
    CScriptControllerParams_Ctor(&t);
    t.b22 = 3;
    if (CControllerManager_HasController((u8 *) actor + 0xe0, 0x18, 0)) {
        CControllerManager_KillByType((u8 *) actor + 0xe0, 0x18, 1);
    }
    Actor_PushController(actor, 0x18, &t, 0);
    ControllerParams_Dtor(&t);
}
