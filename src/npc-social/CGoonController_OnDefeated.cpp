/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct M2 {
    u8 pad[0x10];
    s32 a;
    s32 p14;
    Fx32 b;
    u8 pad2[8];
};

extern "C" {
void CControllerManager_KillChildren(u8 *a, u8 *b);
u8 *Mem_New(s32 a, s32 b, s32 c);
s32 Random_GetRange(s32 a, s32 b);
u8 *CActorObject_CtorFromId(u8 *a, s32 b);
void CAnimationControllerParams_Ctor(void *p);
void CKillControllerParams_Ctor(void *p);
s32 Actor_PushController(u8 *o, s32 a, void *p, s32 b);
void CBlurControllerParams_Ctor(void *p);
void Actor_AddController(u8 *o, s32 a, void *p, s32 b);
void CGoonController_StartSurrender(u8 *p);
void Npc_CountAlienDefeated(u8 *p);
void Npc_CountGoonDefeated(u8 *p, s32 a);
void CGoonController_EscapeXizzle(u8 *p);
void State_AdvanceRobotBossFight(u8 *p);
void CGoonController_EscapeWithPropeller(u8 *p);
void ControllerParams_Dtor(void *p);
extern u8 *gState;

/* Message 0x46: enemy defeated, creates a random hit effect (objects 0x117 to 0x119), then starts the surrender or
 * the escape depending on the id. */
s32 CGoonController_OnDefeated(u8 *self) {
    u8 animParams[0x3c];
    u8 killParams[0x18];
    M2 blurParams;
    u8 *effect;
    s32 animCtrl;
    u16 actorId;

    if (((CGoonController *) self)->isEscaping != 0) {
        ((CGoonController *) self)->isEscaping = 0;
    }
    CControllerManager_KillChildren(((u8 *) ((CGoonController *) self)->actor) + 0xe0, self);
    effect = Mem_New(0x214, 3, 4);
    if (effect != 0) {
        effect = CActorObject_CtorFromId(effect, Random_GetRange(0x117, 0x119));
    }
    ((CActor *) effect)->unk_1F8 &= ~0x40;
    ((CActor *) effect)->flags &= ~0x20000;
    CAnimationControllerParams_Ctor(animParams);
    CKillControllerParams_Ctor(killParams);
    Actor_PushController(effect, 0x1e, killParams, 0);
    ((CAnimationControllerParams *) animParams)->startDelay = 0x10;
    ((CAnimationControllerParams *) animParams)->animId     = 0;
    ((CAnimationControllerParams *) animParams)->showActor  = 1;
    animCtrl                                                = Actor_PushController(effect, 3, animParams, 0);
    CBlurControllerParams_Ctor(&blurParams);
    blurParams.a = (s32) ((CGoonController *) self)->actor;
    blurParams.b = Fx32(0x8000);
    Actor_AddController(effect, 0x45, &blurParams, animCtrl);
    ((CActor *) effect)->flags &= ~1;
    actorId = ((CGoonController *) self)->actor->id;
    if ((actorId != 0x28 || ((GameState *) gState)->robotBossCount == 3) && actorId != 1) {
        CGoonController_StartSurrender(self);
    } else if (actorId == 1) {
        Npc_CountAlienDefeated(((GameState *) gState)->npcs);
        Npc_CountGoonDefeated(((GameState *) gState)->npcs, 0x20);
        CGoonController_EscapeXizzle(self);
    } else {
        if (((GameState *) gState)->robotBossCount <= 3) {
            State_AdvanceRobotBossFight(gState);
        }
        CGoonController_EscapeWithPropeller(self);
    }
    ControllerParams_Dtor(&blurParams);
    ControllerParams_Dtor(killParams);
    ControllerParams_Dtor(animParams);
    return 2;
}
}
