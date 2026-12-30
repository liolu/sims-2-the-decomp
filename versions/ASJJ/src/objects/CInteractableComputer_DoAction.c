/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 gWorld;

void CWaitForControllerParams_Ctor(void *, void *);
void CWaypointControllerParams_Ctor(void *);
void CMenuSwitchControllerParams_Ctor(void *);
void CAnimationControllerParams_Ctor(void *);
void *Actor_FindNearestUsePoint(void *, void *);
void Actor_PushController(void *, s32, void *, void *);
void ControllerParams_Dtor(void *);
s32 IInteractablePlaceable_DoAction(void *, s32);

/* Action 0x52 "Spam Sim": the player walks to the computer, plays its animations then opens menu 0x28 CSpamMenu. */
s32 CInteractableComputer_DoAction(u8 *self, s32 action) {
    u8 params[0x108];
    u8 *world;
    u8 *player;
    u8 *usePoint;
    s32 coord;
    s32 one = 0x1000;

    if (self[action + 0x10] == 0x52) {
        world  = *(u8 **) &gWorld;
        player = *(u8 **) (world + 0xF8);
        CWaitForControllerParams_Ctor(params + 0xBC, world);
        CWaypointControllerParams_Ctor(params + 0x14);
        CMenuSwitchControllerParams_Ctor(params + 0x48);
        CAnimationControllerParams_Ctor(params + 0x80);
        usePoint = Actor_FindNearestUsePoint(((CInteractableComputer *) self)->actor, (u8 *) &((CActor *) player)->pos.x);
        ((CAnimationControllerParams *) (params + 0x80))->animId      = 0x1A;
        ((CAnimationControllerParams *) (params + 0x80))->targetActor = (s32) player;
        ((CAnimationControllerParams *) (params + 0x80))->looping     = 0;
        Actor_PushController(player, 3, params + 0x80, 0);
        ((CAnimationControllerParams *) (params + 0x80))->unk_58 = 0;
        ((CAnimationControllerParams *) (params + 0x80))->unk_4C = (s32) ((CInteractableComputer *) self)->actor;
        ((CAnimationControllerParams *) (params + 0x80))->unk_6C = 0x19;
        Actor_PushController(player, 8, params + 0xBC, 0);
        ((CAnimationControllerParams *) (params + 0x80))->animId = 0x18;
        Actor_PushController(player, 3, params + 0x80, 0);
        ((CMenuSwitchControllerParams *) (params + 0x48))->firstMenuId = 0x28;
        ((CMenuSwitchControllerParams *) (params + 0x48))->firstScreen = 1;
        Actor_PushController(player, 0x37, params + 0x48, 0);
        coord                                                          = *(s32 *) (usePoint + 0x4);
        *(s32 *) (params + 0x8)                                        = coord;
        ((CWaypointControllerParams *) (params + 0x14))->unk_10        = coord;
        coord                                                          = *(s32 *) (usePoint + 0x8);
        *(s32 *) (params + 0xC)                                        = coord;
        ((CWaypointControllerParams *) (params + 0x14))->unk_14        = coord;
        usePoint                                                       = *(u8 **) (usePoint + 0xC);
        *(s32 *) (params + 0x10)                                       = (s32) usePoint;
        ((CWaypointControllerParams *) (params + 0x14))->unk_18        = (s32) usePoint;
        *(s32 *) (params + 0x0)                                        = one;
        *(s32 *) (params + 0x4)                                        = one;
        ((CWaypointControllerParams *) (params + 0x14))->arrivalRadius = one;
        ((CWaypointControllerParams *) (params + 0x14))->unk_2E        = 0;
        Actor_PushController(player, 0x1B, params + 0x14, 0);
        ControllerParams_Dtor(params + 0x80);
        ControllerParams_Dtor(params + 0x48);
        ControllerParams_Dtor(params + 0x14);
        ControllerParams_Dtor(params + 0xBC);
        return 6;
    }
    return IInteractablePlaceable_DoAction(self, action);
}
