/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void CCoreStateControllerParams_Ctor(u8 *a);
void CAnimationControllerParams_Ctor(u8 *a);
void CGradualLookAtControllerParams_Ctor(u8 *a);
void CMessageControllerParams_Ctor(u8 *a);
void CWaitForControllerParams_Ctor(u8 *a);
void CWaypointControllerParams_Ctor(u8 *a);
void Actor_PushController(u8 *ctx, s32 id, u8 *obj, s32 owner);
u8 *Actor_FindNearestUsePoint(u8 *a, u8 *b);
void ControllerParams_Dtor(u8 *a);

/* Pushes the dresser sequence of self for the Sim sim: walk up, opening 0x87, gesture 0x52, message 0x32 (outfit
 * menu), closing 0x88. */
s32 CDresserController_StartUse(CDresserController *self, u8 *sim) {
    u8 fr[0x184];
    u8 *ptr;
    u8 *dresserPos;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 k;
    s32 x;
    s32 y;
    s32 z;
    s32 b;
    s32 eq;
    s32 z0;

    CCoreStateControllerParams_Ctor(fr + 0x54);
    CAnimationControllerParams_Ctor(fr + 0x70);
    CGradualLookAtControllerParams_Ctor(fr + 0xac);
    CMessageControllerParams_Ctor(fr + 0xdc);
    CWaitForControllerParams_Ctor(fr + 0x138);
    CWaypointControllerParams_Ctor(fr + 0xf8);
    ((CMessageControllerParams *) (fr + 0xDC))->message   = 0x20;
    ((CMessageControllerParams *) (fr + 0xDC))->recipient = (s32) self->actor;
    ((CMessageControllerParams *) (fr + 0xDC))->argument  = 0x88;
    Actor_PushController(sim, 0x21, fr + 0xdc, 0);
    ((CCoreStateControllerParams *) (fr + 0x54))->menuState = 0;
    Actor_PushController(sim, 0x26, fr + 0x54, 0);
    ((CMessageControllerParams *) (fr + 0xDC))->message = 0x32;
    *(u8 **) (fr + 0xf4)                                = sim;
    Actor_PushController(sim, 0x21, fr + 0xdc, 0);
    ((CAnimationControllerParams *) (fr + 0x70))->animId         = 0x52;
    ((CAnimationControllerParams *) (fr + 0x70))->sendEndMessage = 0;
    Actor_PushController(sim, 3, fr + 0x70, 0);
    ((CMessageControllerParams *) (fr + 0xDC))->message  = 0x20;
    ((CMessageControllerParams *) (fr + 0xDC))->argument = 0x87;
    Actor_PushController(sim, 0x21, fr + 0xdc, 0);
    ptr                                                        = *(u8 **) (((u8 *) self) + 4);
    z0                                                         = 0;
    dresserPos                                                 = ptr + 0x78;
    v0                                                         = *(s32 *) (ptr + 0x78);
    *(s32 *) (fr + 0x10)                                       = v0;
    ((CGradualLookAtControllerParams *) (fr + 0xAC))->targetX  = v0;
    v1                                                         = *(s32 *) (dresserPos + 4);
    *(s32 *) (fr + 0x14)                                       = v1;
    ((CGradualLookAtControllerParams *) (fr + 0xAC))->targetY  = v1;
    v2                                                         = *(s32 *) (dresserPos + 8);
    *(s32 *) (fr + 0x18)                                       = v2;
    ((CGradualLookAtControllerParams *) (fr + 0xAC))->targetZ  = v2;
    ((CGradualLookAtControllerParams *) (fr + 0xAC))->faceAway = z0;
    k                                                          = 0x199;
    *(s32 *) (fr + 0x4)                                        = k;
    *(s32 *) (fr + 0x1c)                                       = k;
    y                                                          = *(s32 *) (sim + 0x88) + k;
    *(s32 *) (fr + 0x0)                                        = y;
    x                                                          = *(s32 *) (sim + 0x84);
    *(s32 *) (fr + 0x50)                                       = x;
    *(s32 *) (fr + 0x2c)                                       = x;
    ((CWaypointControllerParams *) (fr + 0xF8))->unk_34        = x;
    *(s32 *) (fr + 0x30)                                       = y;
    ((CWaypointControllerParams *) (fr + 0xF8))->unk_38        = y;
    z                                                          = *(s32 *) (sim + 0x8c);
    *(s32 *) (fr + 0x34)                                       = z;
    ((CWaypointControllerParams *) (fr + 0xF8))->unk_3C        = z;
    eq                                                         = z0;
    b                                                          = x;
    *(s32 *) (fr + 0x38)                                       = b;
    if (((CWaypointControllerParams *) (fr + 0xF8))->unk_34 == b) {
        b                    = *(s32 *) (sim + 0x88);
        *(s32 *) (fr + 0x3c) = b;
        if (((CWaypointControllerParams *) (fr + 0xF8))->unk_38 == b) {
            eq = 1;
        }
    }
    if (eq != 0) {
        b                    = *(s32 *) (sim + 0x8c);
        *(s32 *) (fr + 0x40) = b;
        if (((CWaypointControllerParams *) (fr + 0xF8))->unk_3C == b) {
            z0 = 1;
        }
    }
    if (z0 == 0) {
        b                     = ((CWaypointControllerParams *) (fr + 0xF8))->unk_34;
        *(s32 *) (fr + 0x44)  = b;
        *(s32 *) (sim + 0x84) = b;
        b                     = ((CWaypointControllerParams *) (fr + 0xF8))->unk_38;
        *(s32 *) (fr + 0x48)  = b;
        *(s32 *) (sim + 0x88) = b;
        b                     = ((CWaypointControllerParams *) (fr + 0xF8))->unk_3C;
        *(s32 *) (fr + 0x4c)  = b;
        *(s32 *) (sim + 0x8c) = b;
        *(u8 *) (sim + 0xdc)  = 1;
    }
    Actor_PushController(sim, 0x10, fr + 0xac, 0);
    ptr                                                 = Actor_FindNearestUsePoint(*(u8 **) (((u8 *) self) + 4), sim + 0x78);
    v0                                                  = *(s32 *) (ptr + 4);
    *(s32 *) (fr + 0x20)                                = v0;
    ((CWaypointControllerParams *) (fr + 0xF8))->unk_10 = v0;
    v1                                                  = *(s32 *) (ptr + 8);
    *(s32 *) (fr + 0x24)                                = v1;
    ((CWaypointControllerParams *) (fr + 0xF8))->unk_14 = v1;
    v2                                                  = *(s32 *) (ptr + 0xc);
    ((CWaypointControllerParams *) (fr + 0xF8))->unk_2E = 1;
    *(s32 *) (fr + 0x28)                                = v2;
    ((CWaypointControllerParams *) (fr + 0xF8))->unk_18 = v2;
    k                                                   = 0x5000;
    *(s32 *) (fr + 0x8)                                 = k;
    *(s32 *) (fr + 0xc)                                 = k;
    ((CWaypointControllerParams *) (fr + 0xF8))->arrivalRadius = k;
    Actor_PushController(sim, 0x1b, fr + 0xf8, 0);
    ControllerParams_Dtor(fr + 0xf8);
    ControllerParams_Dtor(fr + 0x138);
    ControllerParams_Dtor(fr + 0xdc);
    ControllerParams_Dtor(fr + 0xac);
    ControllerParams_Dtor(fr + 0x70);
    ControllerParams_Dtor(fr + 0x54);
    return 0;
}
