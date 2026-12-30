/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CWaypointControllerParams_Ctor(void *);
void CKillControllerParams_Ctor(void *);
void CFadeControllerParams_Ctor(void *);
void CMessageControllerParams_Ctor(void *);
void CControllerManager_KillChildren(s32, void *);
void Actor_PushController(s32, s32, void *, void *);
s32 CActor_GetBasicAnim(s32, s32);
void Actor_PlayAnim(s32, s32, s32, s32, s32);
void ControllerParams_Dtor(void *);

/* Makes the NPC leave: walks to destination, opens the door (+0x48, message 0x26), fades out and removes the
 * actor. */
s32 CGuisseppiController_StartLeaveByDoor(CGuisseppiController *self, FxVec3 *destination) {
    u8 params[0x98];
    s32 destX;
    s32 destY;
    s32 destZ;

    CWaypointControllerParams_Ctor(params + 0xC);
    CKillControllerParams_Ctor(params + 0x40);
    CFadeControllerParams_Ctor(params + 0x58);
    CMessageControllerParams_Ctor(params + 0x7C);
    CControllerManager_KillChildren((s32) self->actor + 0xE0, self);
    Actor_PushController((s32) self->actor, 0x1E, params + 0x40, self);
    Actor_PlayAnim((s32) self->actor, CActor_GetBasicAnim((s32) self->actor, 0), 1, 1, 0);
    ((CFadeControllerParams *) (params + 0x58))->removeInteraction = 1;
    Actor_PushController((s32) self->actor, 0x46, params + 0x58, self);
    if (self->exitDoor != 0) {
        ((CMessageControllerParams *) (params + 0x7C))->recipient = (s32) self->actor;
        ((CMessageControllerParams *) (params + 0x7C))->argument  = self->exitDoor;
        ((CMessageControllerParams *) (params + 0x7C))->message   = 0x26;
        Actor_PushController((s32) self->actor, 0x21, params + 0x7C, self);
    }
    destX                                                    = destination->x;
    *(s32 *) (params + 0x0)                                  = destX;
    ((CWaypointControllerParams *) (params + 0xC))->unk_10   = destX;
    destY                                                    = destination->y;
    *(s32 *) (params + 0x4)                                  = destY;
    ((CWaypointControllerParams *) (params + 0xC))->unk_14   = destY;
    destZ                                                    = destination->z;
    *(s32 *) (params + 0x8)                                  = destZ;
    ((CWaypointControllerParams *) (params + 0xC))->unk_18   = destZ;
    ((CWaypointControllerParams *) (params + 0xC))->keepFade = 1;
    Actor_PushController((s32) self->actor, 0x1B, params + 0xC, self);
    ControllerParams_Dtor(params + 0x7C);
    ControllerParams_Dtor(params + 0x58);
    ControllerParams_Dtor(params + 0x40);
    ControllerParams_Dtor(params + 0xC);
    return 0;
}
