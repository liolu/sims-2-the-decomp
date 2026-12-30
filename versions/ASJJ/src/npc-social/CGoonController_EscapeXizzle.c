/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
extern void Actor_PushController(s32, s32, void *, s32);
extern void ControllerParams_Dtor(void *);
extern void CKillControllerParams_Ctor(void *);
extern void CMoveToControllerParams_Ctor(void *);
extern void CAnimationControllerParams_Ctor(void *);
extern void CAttachObjectControllerParams_Ctor(void *);
extern void CAttachedObjAnimControllerParams_Ctor(void *);
extern s32 CGoonController_GetSound(void *, s32);

/* Escape of Emperor Xizzle (NPC 1): plays animation 0x79 with sound 3 of the gang, then removes the actor; sets
 * +0x40. */
void CGoonController_EscapeXizzle(CGoonController *self) {
    u8 params[192];

    CAnimationControllerParams_Ctor(params + 0);
    CAttachObjectControllerParams_Ctor(params + 60);
    CAttachedObjAnimControllerParams_Ctor(params + 96);
    CKillControllerParams_Ctor(params + 120);
    CMoveToControllerParams_Ctor(params + 144);
    self->isEscaping = 1;
    Actor_PushController((s32) self->actor, 0x1E, params + 120, 0);
    ((CAnimationControllerParams *) params)->soundId = CGoonController_GetSound(self, 3);
    ((CAnimationControllerParams *) params)->animId  = 0x79;
    Actor_PushController((s32) self->actor, 3, params + 0, 0);
    ControllerParams_Dtor(params + 144);
    ControllerParams_Dtor(params + 120);
    ControllerParams_Dtor(params + 96);
    ControllerParams_Dtor(params + 60);
    ControllerParams_Dtor(params + 0);
}
