/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void Actor_PushController(s32 ctx, s32 id, u8 *obj, s32 owner);
void CMessageControllerParams_Ctor(u8 *a);
void CAnimationControllerParams_Ctor(u8 *a);
void CWaitForControllerParams_Ctor(u8 *a);
void CMenuSwitchControllerParams_Ctor(u8 *a);
void CSFXControllerParams_Ctor(u8 *a);
void CGradualLookAtControllerParams_Ctor(u8 *a);
u8 *Actor_FindNearestUsePoint(u8 *a, s32 b);
void CWaypointControllerParams_Ctor(u8 *a);
void ControllerParams_Dtor(u8 *a);

/* The Sim sim walks to the panel and opens it (0x87, sound 0x104), a controller 55 opens menu +0x28, the Sim waits
 * for it to close, then sends message 4. */
void CStatPanelController_StartUse(u8 *self, s32 sim) {
    u8 params[0x190];
    CActor *panel;
    u8 *point;
    s32 posX;
    s32 posY;
    s32 posZ;

    CMessageControllerParams_Ctor(params + 0x2c);
    ((CMessageControllerParams *) (params + 0x2C))->recipient = (s32) ((CStatPanelController *) self)->actor;
    ((CMessageControllerParams *) (params + 0x2C))->argument  = sim;
    ((CMessageControllerParams *) (params + 0x2C))->message   = 4;
    Actor_PushController(sim, 0x21, params + 0x2c, 0);
    CAnimationControllerParams_Ctor(params + 0x48);
    ((CAnimationControllerParams *) (params + 0x48))->animId      = 0x1a;
    ((CAnimationControllerParams *) (params + 0x48))->targetActor = sim;
    ((CAnimationControllerParams *) (params + 0x48))->looping     = 0;
    Actor_PushController(sim, 3, params + 0x48, 0);
    CWaitForControllerParams_Ctor(params + 0x148);
    ((CWaitForControllerParams *) (params + 0x148))->lookTarget = (s32) ((CStatPanelController *) self)->actor;
    ((CWaitForControllerParams *) (params + 0x148))->duration   = 0;
    ((CWaitForControllerParams *) (params + 0x148))->waitAnim   = 0x19;
    Actor_PushController(sim, 8, params + 0x148, 0);
    ((CAnimationControllerParams *) (params + 0x48))->animId  = 0x18;
    ((CAnimationControllerParams *) (params + 0x48))->looping = 0;
    Actor_PushController(sim, 3, params + 0x48, 0);
    CMenuSwitchControllerParams_Ctor(params + 0x84);
    ((CMenuSwitchControllerParams *) (params + 0x84))->firstMenuId = ((CStatPanelController *) self)->menuId;
    Actor_PushController(sim, 0x37, params + 0x84, 0);
    ((CAnimationControllerParams *) (params + 0x48))->animId      = 0x87;
    ((CAnimationControllerParams *) (params + 0x48))->targetActor = (s32) ((CStatPanelController *) self)->actor;
    ((CAnimationControllerParams *) (params + 0x48))->looping     = 0;
    Actor_PushController(sim, 3, params + 0x48, 0);
    CSFXControllerParams_Ctor(params + 0xbc);
    ((CSFXControllerParams *) (params + 0xBC))->soundId = 0x104;
    panel                                               = ((CStatPanelController *) self)->actor;
    point                                               = (u8 *) &panel->pos.x;
    posX                                                = panel->pos.x;
    *(s32 *) (params + 0x8)                             = posX;
    ((CSFXControllerParams *) (params + 0xBC))->posX    = posX;
    posY                                                = *(s32 *) (point + 0x4);
    *(s32 *) (params + 0xc)                             = posY;
    ((CSFXControllerParams *) (params + 0xBC))->posY    = posY;
    posZ                                                = *(s32 *) (point + 0x8);
    *(s32 *) (params + 0x10)                            = posZ;
    ((CSFXControllerParams *) (params + 0xBC))->posZ    = posZ;
    Actor_PushController(sim, 0x2d, params + 0xbc, 0);
    ((CAnimationControllerParams *) (params + 0x48))->animId      = 0x52;
    ((CAnimationControllerParams *) (params + 0x48))->targetActor = sim;
    Actor_PushController(sim, 3, params + 0x48, 0);
    CGradualLookAtControllerParams_Ctor(params + 0xe4);
    panel                                                         = ((CStatPanelController *) self)->actor;
    point                                                         = (u8 *) &panel->pos.x;
    posX                                                          = panel->pos.x;
    *(s32 *) (params + 0x14)                                      = posX;
    ((CGradualLookAtControllerParams *) (params + 0xE4))->targetX = posX;
    posY                                                          = *(s32 *) (point + 0x4);
    *(s32 *) (params + 0x18)                                      = posY;
    ((CGradualLookAtControllerParams *) (params + 0xE4))->targetY = posY;
    posZ                                                          = *(s32 *) (point + 0x8);
    *(s32 *) (params + 0x1c)                                      = posZ;
    ((CGradualLookAtControllerParams *) (params + 0xE4))->targetZ = posZ;
    Actor_PushController(sim, 0x10, params + 0xe4, (s32) self);
    point = Actor_FindNearestUsePoint(*(u8 **) (self + 4), sim + 0x78);
    CWaypointControllerParams_Ctor(params + 0x114);
    *(s32 *) (params + 0x0)                                         = 0x2000;
    *(s32 *) (params + 0x4)                                         = 0x2000;
    ((CWaypointControllerParams *) (params + 0x114))->arrivalRadius = 0x2000;
    posX                                                            = *(s32 *) (point + 0x4);
    *(s32 *) (params + 0x20)                                        = posX;
    ((CWaypointControllerParams *) (params + 0x114))->unk_10        = posX;
    posY                                                            = *(s32 *) (point + 0x8);
    *(s32 *) (params + 0x24)                                        = posY;
    ((CWaypointControllerParams *) (params + 0x114))->unk_14        = posY;
    posZ                                                            = *(s32 *) (point + 0xc);
    ((CWaypointControllerParams *) (params + 0x114))->unk_2E        = 1;
    *(s32 *) (params + 0x28)                                        = posZ;
    ((CWaypointControllerParams *) (params + 0x114))->unk_18        = posZ;
    Actor_PushController(sim, 0x1b, params + 0x114, (s32) self);
    ControllerParams_Dtor(params + 0x114);
    ControllerParams_Dtor(params + 0xe4);
    ControllerParams_Dtor(params + 0xbc);
    ControllerParams_Dtor(params + 0x84);
    ControllerParams_Dtor(params + 0x148);
    ControllerParams_Dtor(params + 0x48);
    ControllerParams_Dtor(params + 0x2c);
}
