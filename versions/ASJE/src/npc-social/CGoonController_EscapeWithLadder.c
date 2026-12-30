/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
M2C_UNK CAnimationControllerParams_Ctor(void *);
M2C_UNK CAttachObjectControllerParams_Ctor(void *);
M2C_UNK CAttachedObjAnimControllerParams_Ctor(void *);
M2C_UNK CKillControllerParams_Ctor(void *);
M2C_UNK CMoveToControllerParams_Ctor(void *);
M2C_UNK Actor_PushController(void *, s32, void *, s32);
M2C_UNK CGoonController_GetSound(void *, s32);
M2C_UNK ControllerParams_Dtor(void *);

/* Escape of thugs 0x18 to 0x1B: takes out a ladder (object 0x114), plays animation 0x7E with sound 3 of the gang,
 * then removes the enemy. */
void CGoonController_EscapeWithLadder(void *self) {
    u8 params[0xC0];
    CGoonController *a;

    ((u8 *) a) = (u8 *) self;
    CAnimationControllerParams_Ctor(params + 0x0);
    CAttachObjectControllerParams_Ctor(params + 0x3C);
    CAttachedObjAnimControllerParams_Ctor(params + 0x60);
    CKillControllerParams_Ctor(params + 0x78);
    CMoveToControllerParams_Ctor(params + 0x90);
    Actor_PushController(a->actor, 0x1E, params + 0x78, 0);
    Actor_PushController(a->actor, 0x22, params + 0x3C, 0);
    ((CAnimationControllerParams *) params)->soundId = CGoonController_GetSound(a, 0x3);
    ((CAnimationControllerParams *) params)->animId  = 0x7E;
    Actor_PushController(a->actor, 0x3, params + 0x0, 0);
    ((CAttachObjectControllerParams *) (params + 0x3C))->animId = 0;
    ((CAttachObjectControllerParams *) (params + 0x3C))->unk_10 = 0x114;
    Actor_PushController(a->actor, 0x22, params + 0x3C, 0);
    ControllerParams_Dtor(params + 0x90);
    ControllerParams_Dtor(params + 0x78);
    ControllerParams_Dtor(params + 0x60);
    ControllerParams_Dtor(params + 0x3C);
    ControllerParams_Dtor(params + 0x0);
}
