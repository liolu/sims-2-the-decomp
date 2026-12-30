/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern void CAnimationControllerParams_Ctor(void *);
extern void CControllerManager_KillByType(void *, s32, s32);
extern void CMessageControllerParams_Ctor(void *);
extern void Actor_PushController(s32, s32, void *, s32);
extern void CClothingControllerParams_Ctor(void *);
extern void ControllerParams_Dtor(void *);
extern s32 Random_Chance(s32);
extern void CSetDirtyControllerParams_Ctor(void *);
extern void CActorFlagControllerParams_Ctor(void *);
extern void CSFXControllerParams_Ctor(void *);

/* Makes the Sim (sim) get out of the shower: stops the sound, gets out, puts the saved outfit (+0x2D) back on;
 * Random_Chance(20) decides whether the shower gets dirty. */
void CShowerController_StopShower(CShowerController *self, s32 sim) {
    u8 params[0xD0];

    CAnimationControllerParams_Ctor(params + 0x00);
    CControllerManager_KillByType((u8 *) sim + 0xE0, 8, 0);
    CMessageControllerParams_Ctor(params + 0x3C);
    ((CMessageControllerParams *) (params + 0x3C))->message   = 0x15;
    ((CMessageControllerParams *) (params + 0x3C))->recipient = (s32) self->actor;
    Actor_PushController(sim, 0x21, params + 0x3C, 0);
    if (self->previousOutfit != 5) {
        CClothingControllerParams_Ctor(params + 0x58);
        ((CClothingControllerParams *) (params + 0x58))->desiredOutfit = self->previousOutfit;
        Actor_PushController(sim, 0x3D, params + 0x58, 0);
        ControllerParams_Dtor(params + 0x58);
    }
    if (Random_Chance(0x14) != 0) {
        CSetDirtyControllerParams_Ctor(params + 0x74);
        *(s32 *) (params + 0x84)                                   = (s32) ((CController *) ((u8 *) self))->actor;
        ((CSetDirtyControllerParams *) (params + 0x74))->makeDirty = 1;
        ((CSetDirtyControllerParams *) (params + 0x74))->cleanId   = 0xB9;
        Actor_PushController(sim, 0x3E, params + 0x74, 0);
        ControllerParams_Dtor(params + 0x74);
    }
    ((CAnimationControllerParams *) params)->animId      = 0x27;
    ((CAnimationControllerParams *) params)->targetActor = (s32) self->actor;
    ((CAnimationControllerParams *) params)->looping     = 1;
    ((CAnimationControllerParams *) params)->stopExtras  = 1;
    Actor_PushController(sim, 3, params + 0x00, 0);
    ((CAnimationControllerParams *) params)->stopExtras = 0;
    CActorFlagControllerParams_Ctor(params + 0x8C);
    ((CActorFlagControllerParams *) (params + 0x8C))->flagMask = 0x800000;
    *(s32 *) (params + 0x9C)                                   = sim;
    Actor_PushController(sim, 0x36, params + 0x8C, 0);
    ((CAnimationControllerParams *) params)->animId      = 0x3E;
    ((CAnimationControllerParams *) params)->targetActor = sim;
    ((CAnimationControllerParams *) params)->looping     = 0;
    Actor_PushController(sim, 3, params + 0x00, 0);
    ((CAnimationControllerParams *) params)->animId      = 0x2A;
    ((CAnimationControllerParams *) params)->targetActor = (s32) self->actor;
    ((CAnimationControllerParams *) params)->looping     = 1;
    Actor_PushController(sim, 3, params + 0x00, 0);
    CSFXControllerParams_Ctor(params + 0xA8);
    *(s32 *) (params + 0xCC) = (s32) (((u8 *) self) + 0x28);
    Actor_PushController(sim, 0x2D, params + 0xA8, 0);
    ControllerParams_Dtor(params + 0xA8);
    ControllerParams_Dtor(params + 0x8C);
    ControllerParams_Dtor(params + 0x3C);
    ControllerParams_Dtor(params + 0x00);
}
