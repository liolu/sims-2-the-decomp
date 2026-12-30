/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CMenuSwitchControllerParams_Ctor(void *);
void Actor_PushController(void *, s32, void *, s32);
void *Actor_FindNearestUsePoint(void *, void *);
void CMoveToControllerParams_Ctor(void *);
void CAnimationControllerParams_Ctor(void *);
void CGradualLookAtControllerParams_Ctor(void *);
void ControllerParams_Dtor(void *);
extern GameWorld *gWorld;
extern void *gState;

/* Makes the player walk into the elevator, then schedules menu 2 (CMap) for room room (0xD lobby, 0x1B 2nd floor,
 * 0x14 penthouse, 0x13 terrace); sets bit 0x80000 of State. */
void CInteractableElevator_GoToRoom(CInteractableElevator *self, s32 room) {
    u8 frame[0x100];
    CActor *hero;
    void *usePoint;
    u8 *posPtr;
    s32 *pointData;
    s32 coord;
    u32 *flags;

    hero = gWorld->player;
    CMenuSwitchControllerParams_Ctor(frame + 0x2C);
    ((CMenuSwitchControllerParams *) (frame + 0x2C))->firstArg3    = 0;
    ((CMenuSwitchControllerParams *) (frame + 0x2C))->firstScreen  = 0;
    ((CMenuSwitchControllerParams *) (frame + 0x2C))->firstArg1    = 0;
    ((CMenuSwitchControllerParams *) (frame + 0x2C))->firstMenuId  = 2;
    ((CMenuSwitchControllerParams *) (frame + 0x2C))->secondScreen = 1;
    ((CMenuSwitchControllerParams *) (frame + 0x2C))->secondMenuId = 0xC;
    ((CMenuSwitchControllerParams *) (frame + 0x2C))->secondArg1   = 4;
    if (room == 0xD) {
        ((CMenuSwitchControllerParams *) (frame + 0x2C))->firstArg3 = 2;
    }
    ((CMenuSwitchControllerParams *) (frame + 0x2C))->firstArg2 = room;
    Actor_PushController(hero, 0x37, frame + 0x2C, 0);
    CMoveToControllerParams_Ctor(frame + 0x64);
    *(s32 *) (frame + 0x00)                                    = 0x3000;
    *(s32 *) (frame + 0x04)                                    = 0x3000;
    ((CMoveToControllerParams *) (frame + 0x64))->stopDistance = 0x3000;
    usePoint                                                   = Actor_FindNearestUsePoint(self->actor, (u8 *) &hero->pos.x);
    if (usePoint != NULL) {
        pointData                                             = (s32 *) usePoint;
        coord                                                 = pointData[1];
        *(s32 *) (frame + 0x08)                               = coord;
        ((CMoveToControllerParams *) (frame + 0x64))->targetX = coord;
        coord                                                 = pointData[2];
        *(s32 *) (frame + 0x0C)                               = coord;
        ((CMoveToControllerParams *) (frame + 0x64))->targetY = coord;
        coord                                                 = pointData[3];
        *(s32 *) (frame + 0x10)                               = coord;
        ((CMoveToControllerParams *) (frame + 0x64))->targetZ = coord;
    } else {
        posPtr                                                = (u8 *) &self->actor->pos.x;
        coord                                                 = *(s32 *) posPtr;
        *(s32 *) (frame + 0x14)                               = coord;
        ((CMoveToControllerParams *) (frame + 0x64))->targetX = coord;
        coord                                                 = *(s32 *) (posPtr + 4);
        *(s32 *) (frame + 0x18)                               = coord;
        ((CMoveToControllerParams *) (frame + 0x64))->targetY = coord;
        coord                                                 = *(s32 *) (posPtr + 8);
        *(s32 *) (frame + 0x1C)                               = coord;
        ((CMoveToControllerParams *) (frame + 0x64))->targetZ = coord;
    }
    Actor_PushController(hero, 6, frame + 0x64, 0);
    CAnimationControllerParams_Ctor(frame + 0x90);
    ((CAnimationControllerParams *) (frame + 0x90))->animId      = 0x87;
    ((CAnimationControllerParams *) (frame + 0x90))->targetActor = (s32) self->actor;
    ((CAnimationControllerParams *) (frame + 0x90))->soundId     = 0x4F;
    ((CAnimationControllerParams *) (frame + 0x90))->looping     = 0;
    Actor_PushController(hero, 3, frame + 0x90, 0);
    CGradualLookAtControllerParams_Ctor(frame + 0xCC);
    usePoint                                                     = self->actor;
    posPtr                                                       = (u8 *) usePoint + 0x78;
    coord                                                        = *(s32 *) posPtr;
    *(s32 *) (frame + 0x20)                                      = coord;
    ((CGradualLookAtControllerParams *) (frame + 0xCC))->targetX = coord;
    coord                                                        = *(s32 *) (posPtr + 4);
    *(s32 *) (frame + 0x24)                                      = coord;
    ((CGradualLookAtControllerParams *) (frame + 0xCC))->targetY = coord;
    coord                                                        = *(s32 *) (posPtr + 8);
    *(s32 *) (frame + 0x28)                                      = coord;
    ((CGradualLookAtControllerParams *) (frame + 0xCC))->targetZ = coord;
    Actor_PushController(hero, 0x10, frame + 0xCC, 0);
    flags  = (u32 *) gState;
    *flags = *flags | 0x80000;
    ControllerParams_Dtor(frame + 0xCC);
    ControllerParams_Dtor(frame + 0x90);
    ControllerParams_Dtor(frame + 0x64);
    ControllerParams_Dtor(frame + 0x2C);
}
