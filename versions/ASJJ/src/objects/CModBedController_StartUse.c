/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CCoreStateControllerParams_Ctor(u8 *a);
void CAnimationControllerParams_Ctor(u8 *a);
void CGradualLookAtControllerParams_Ctor(u8 *a);
void CMessageControllerParams_Ctor(u8 *a);
void CWaitForControllerParams_Ctor(u8 *a);
void CWaypointControllerParams_Ctor(u8 *a);
void CActorFlagControllerParams_Ctor(u8 *a);
void CClothingControllerParams_Ctor(u8 *a);
void Actor_PushController(u8 *ctx, s32 id, u8 *obj, s32 owner);
u8 *Actor_FindNearestUsePoint(u8 *a, u8 *b);
void ControllerParams_Dtor(u8 *a);
void Clothing_SetCurrentType(u8 *a, s32 b, s32 c);
extern GameState *gState;

/* Queues the bed use for the Sim (sim): approach, outfit 5, get in 0xA7, wait, message 0x32 (effect), get out
 * 0xA8; durations depend on objects 0xB3 and 0xB6. */
s32 CModBedController_StartUse(CModBedController *self, CActor *sim) {
    u8 params[0x1d4];
    CActor *bed;
    u8 *bedPos;
    u8 *usePoint;
    s32 posX;
    s32 posY;
    s32 posZ;
    s32 scale;
    s32 rotX;
    s32 rotY;
    s32 rotZ;
    s32 angle;
    s32 isSame;
    s32 unchanged;
    s32 outfit;

    CCoreStateControllerParams_Ctor(params + 0x54);
    CAnimationControllerParams_Ctor(params + 0x70);
    CGradualLookAtControllerParams_Ctor(params + 0xac);
    CMessageControllerParams_Ctor(params + 0xdc);
    CWaitForControllerParams_Ctor(params + 0x18c);
    CWaypointControllerParams_Ctor(params + 0xf8);
    outfit                                                    = gState->unk_12;
    ((CMessageControllerParams *) (params + 0xDC))->message   = 0x20;
    ((CMessageControllerParams *) (params + 0xDC))->recipient = (s32) self->actor;
    ((CMessageControllerParams *) (params + 0xDC))->argument  = 0x88;
    Actor_PushController(((u8 *) sim), 0x21, params + 0xdc, 0);
    ((CCoreStateControllerParams *) (params + 0x54))->menuState = 0;
    Actor_PushController(((u8 *) sim), 0x26, params + 0x54, 0);
    if (outfit != 5) {
        CClothingControllerParams_Ctor(params + 0x12c);
        ((CClothingControllerParams *) (params + 0x12C))->desiredOutfit = outfit;
        Actor_PushController(((u8 *) sim), 0x3d, params + 0x12c, 0);
        ControllerParams_Dtor(params + 0x12c);
    }
    CActorFlagControllerParams_Ctor(params + 0x148);
    ((CActorFlagControllerParams *) (params + 0x148))->targetActor = sim;
    ((CActorFlagControllerParams *) (params + 0x148))->flagMask    = 0x800000;
    ((CActorFlagControllerParams *) (params + 0x148))->setMode     = 1;
    Actor_PushController(((u8 *) sim), 0x36, params + 0x148, 0);
    ((CAnimationControllerParams *) (params + 0x70))->animId         = 0xa8;
    ((CAnimationControllerParams *) (params + 0x70))->sendEndMessage = 0;
    Actor_PushController(((u8 *) sim), 3, params + 0x70, 0);
    ((CWaitForControllerParams *) (params + 0x18C))->duration = 0xa;
    ((CWaitForControllerParams *) (params + 0x18C))->waitAnim = 0xa6;
    ((CWaitForControllerParams *) (params + 0x18C))->exitKeys = 0;
    Actor_PushController(((u8 *) sim), 8, params + 0x18c, 0);
    ((CMessageControllerParams *) (params + 0xDC))->message  = 0x20;
    ((CMessageControllerParams *) (params + 0xDC))->argument = 0x87;
    Actor_PushController(((u8 *) sim), 0x21, params + 0xdc, 0);
    switch (self->actor->id) {
        case 0xb3:
            ((CWaitForControllerParams *) (params + 0x18C))->duration = 0x3c;
            ((CWaitForControllerParams *) (params + 0x18C))->exitKeys = 0;
            ((CWaitForControllerParams *) (params + 0x18C))->waitAnim = 0xa6;
            Actor_PushController(((u8 *) sim), 8, params + 0x18c, 0);
            ((CMessageControllerParams *) (params + 0xDC))->message = 0x32;
            *(u8 **) (params + 0xf4)                                = ((u8 *) sim);
            Actor_PushController(((u8 *) sim), 0x21, params + 0xdc, 0);
            ((CWaitForControllerParams *) (params + 0x18C))->duration = 0x3c;
            ((CWaitForControllerParams *) (params + 0x18C))->waitAnim = 0xa6;
            ((CWaitForControllerParams *) (params + 0x18C))->exitKeys = 0;
            Actor_PushController(((u8 *) sim), 8, params + 0x18c, 0);
            break;
        case 0xb6:
            ((CWaitForControllerParams *) (params + 0x18C))->duration = 0x1e;
            ((CWaitForControllerParams *) (params + 0x18C))->exitKeys = 0;
            ((CWaitForControllerParams *) (params + 0x18C))->waitAnim = 0xa6;
            Actor_PushController(((u8 *) sim), 8, params + 0x18c, 0);
            ((CMessageControllerParams *) (params + 0xDC))->message = 0x32;
            Actor_PushController(((u8 *) sim), 0x21, params + 0xdc, 0);
            ((CWaitForControllerParams *) (params + 0x18C))->duration = 0x3c;
            ((CWaitForControllerParams *) (params + 0x18C))->waitAnim = 0xa6;
            ((CWaitForControllerParams *) (params + 0x18C))->exitKeys = 0;
            Actor_PushController(((u8 *) sim), 8, params + 0x18c, 0);
            break;
    }
    ((CMessageControllerParams *) (params + 0xDC))->message  = 0x20;
    ((CMessageControllerParams *) (params + 0xDC))->argument = 0x88;
    Actor_PushController(((u8 *) sim), 0x21, params + 0xdc, 0);
    ((CAnimationControllerParams *) (params + 0x70))->animId         = 0xa7;
    ((CAnimationControllerParams *) (params + 0x70))->sendEndMessage = 0;
    Actor_PushController(((u8 *) sim), 3, params + 0x70, 0);
    ((CActorFlagControllerParams *) (params + 0x148))->setMode = 0;
    Actor_PushController(((u8 *) sim), 0x36, params + 0x148, 0);
    ((CMessageControllerParams *) (params + 0xDC))->message  = 0x20;
    ((CMessageControllerParams *) (params + 0xDC))->argument = 0x87;
    Actor_PushController(((u8 *) sim), 0x21, params + 0xdc, 0);
    if (outfit != 5) {
        CClothingControllerParams_Ctor(params + 0x164);
        ((CClothingControllerParams *) (params + 0x164))->desiredOutfit = 5;
        Actor_PushController(((u8 *) sim), 0x3d, params + 0x164, 0);
        ControllerParams_Dtor(params + 0x164);
    } else {
        Clothing_SetCurrentType((u8 *) gState + 0xc, 5, 0);
    }
    usePoint                 = Actor_FindNearestUsePoint(*(u8 **) (((u8 *) self) + 4), ((u8 *) sim) + 0x78);
    bed                      = self->actor;
    unchanged                = 0;
    bedPos                   = (u8 *) &bed->pos.x;
    posX                     = bed->pos.x;
    *(s32 *) (params + 0x10) = posX;
    ((CGradualLookAtControllerParams *) (params + 0xAC))->targetX  = posX;
    posY                                                           = *(s32 *) (bedPos + 4);
    *(s32 *) (params + 0x14)                                       = posY;
    ((CGradualLookAtControllerParams *) (params + 0xAC))->targetY  = posY;
    posZ                                                           = *(s32 *) (bedPos + 8);
    *(s32 *) (params + 0x18)                                       = posZ;
    ((CGradualLookAtControllerParams *) (params + 0xAC))->targetZ  = posZ;
    ((CGradualLookAtControllerParams *) (params + 0xAC))->faceAway = unchanged;
    scale                                                          = 0x199;
    *(s32 *) (params + 0x4)                                        = scale;
    *(s32 *) (params + 0x1c)                                       = scale;
    rotY                                                           = sim->rot.y + scale;
    *(s32 *) (params + 0x0)                                        = rotY;
    rotX                                                           = sim->rot.x;
    *(s32 *) (params + 0x50)                                       = rotX;
    *(s32 *) (params + 0x2c)                                       = rotX;
    ((CClothingControllerParams *) (params + 0x164))->unk_1C       = rotX;
    *(s32 *) (params + 0x30)                                       = rotY;
    ((CClothingControllerParams *) (params + 0x164))->unk_20       = rotY;
    rotZ                                                           = sim->rot.z;
    *(s32 *) (params + 0x34)                                       = rotZ;
    ((CClothingControllerParams *) (params + 0x164))->unk_24       = rotZ;
    isSame                                                         = unchanged;
    angle                                                          = rotX;
    *(s32 *) (params + 0x38)                                       = angle;
    if (((CClothingControllerParams *) (params + 0x164))->unk_1C == angle) {
        angle                    = sim->rot.y;
        *(s32 *) (params + 0x3c) = angle;
        if (((CClothingControllerParams *) (params + 0x164))->unk_20 == angle) {
            isSame = 1;
        }
    }
    if (isSame != 0) {
        angle                    = sim->rot.z;
        *(s32 *) (params + 0x40) = angle;
        if (((CClothingControllerParams *) (params + 0x164))->unk_24 == angle) {
            unchanged = 1;
        }
    }
    if (unchanged == 0) {
        angle                    = ((CClothingControllerParams *) (params + 0x164))->unk_1C;
        *(s32 *) (params + 0x44) = angle;
        sim->rot.x               = angle;
        angle                    = ((CClothingControllerParams *) (params + 0x164))->unk_20;
        *(s32 *) (params + 0x48) = angle;
        sim->rot.y               = angle;
        angle                    = ((CClothingControllerParams *) (params + 0x164))->unk_24;
        *(s32 *) (params + 0x4c) = angle;
        sim->rot.z               = angle;
        sim->transformDirty      = 1;
    }
    Actor_PushController(((u8 *) sim), 0x10, params + 0xac, 0);
    posX                                                           = *(s32 *) (usePoint + 4);
    *(s32 *) (params + 0x20)                                       = posX;
    ((CWaypointControllerParams *) (params + 0xF8))->unk_10        = posX;
    posY                                                           = *(s32 *) (usePoint + 8);
    *(s32 *) (params + 0x24)                                       = posY;
    ((CWaypointControllerParams *) (params + 0xF8))->unk_14        = posY;
    posZ                                                           = *(s32 *) (usePoint + 0xc);
    *(s32 *) (params + 0x28)                                       = posZ;
    ((CWaypointControllerParams *) (params + 0xF8))->unk_18        = posZ;
    scale                                                          = 0x1000;
    *(s32 *) (params + 0x8)                                        = scale;
    *(s32 *) (params + 0xc)                                        = scale;
    ((CWaypointControllerParams *) (params + 0xF8))->arrivalRadius = scale;
    ((CWaypointControllerParams *) (params + 0xF8))->unk_2E        = 1;
    Actor_PushController(((u8 *) sim), 0x1b, params + 0xf8, 0);
    ControllerParams_Dtor(params + 0x148);
    ControllerParams_Dtor(params + 0xf8);
    ControllerParams_Dtor(params + 0x18c);
    ControllerParams_Dtor(params + 0xdc);
    ControllerParams_Dtor(params + 0xac);
    ControllerParams_Dtor(params + 0x70);
    ControllerParams_Dtor(params + 0x54);
    return 0;
}
