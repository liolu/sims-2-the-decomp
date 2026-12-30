/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 gState[];

void CControllerManager_KillChildren(void *, void *);
void Npc_CountAlienDefeated(void *);
void Npc_CountGoonDefeated(void *, s32);
void CAnimationControllerParams_Ctor(void *);
void CAttachObjectControllerParams_Ctor(void *);
void CKillControllerParams_Ctor(void *);
void Actor_PushController(void *, s32, void *, void *);
void CAttachedObjAnimControllerParams_Ctor(void *);
void ControllerParams_Dtor(void *);
void CGoonController_EscapeXizzle(void *);

/* Message 0x5D: eliminates the enemy, plays animation 0x80, replaces it with a puddle (object 0x115) and counts
 * one captured alien (State +0x74). */
s32 CGoonController_OnTurnedToPuddle(CGoonController *self) {
    volatile s32 tmp[1];
    u8 params[0x90];
    u8 *state;

    CControllerManager_KillChildren(((u8 *) self->actor) + 0xe0, self);
    state = *(u8 **) gState;
    Npc_CountAlienDefeated(state + 0x21dc);
    state = *(u8 **) gState;
    Npc_CountGoonDefeated(state + 0x21dc, 0x20);
    if (self->actor->id != 1) {
        CAnimationControllerParams_Ctor(params + 0x0);
        CAttachObjectControllerParams_Ctor(params + 0x3c);
        CKillControllerParams_Ctor(params + 0x60);
        Actor_PushController(self->actor, 0x1e, params + 0x60, 0);
        Actor_PushController(self->actor, 0x22, params + 0x3c, 0);
        ((CAnimationControllerParams *) params)->animId = 0x80;
        Actor_PushController(self->actor, 3, params + 0x0, 0);
        CAttachedObjAnimControllerParams_Ctor(params + 0x78);
        ((CAttachedObjAnimControllerParams *) (params + 0x78))->animId = 0;
        Actor_PushController(self->actor, 0x23, params + 0x78, 0);
        ((CAttachObjectControllerParams *) (params + 0x3C))->unk_10 = 0x115;
        ((CAttachObjectControllerParams *) (params + 0x3C))->animId = 0xc8;
        Actor_PushController(self->actor, 0x22, params + 0x3c, 0);
        ControllerParams_Dtor(params + 0x78);
        ControllerParams_Dtor(params + 0x60);
        ControllerParams_Dtor(params + 0x3c);
        ControllerParams_Dtor(params + 0x0);
    } else {
        CGoonController_EscapeXizzle(self);
    }
    state                   = *(u8 **) gState;
    *(s32 *) (state + 0x74) = *(s32 *) (state + 0x74) + 1;
    return 0;
}
