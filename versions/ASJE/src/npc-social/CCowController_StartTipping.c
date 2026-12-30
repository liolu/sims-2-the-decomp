/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern void CControllerManager_KillChildren(void *, void *);
extern void Actor_PushController(void *, s32, void *, void *);
extern void CCoreStateControllerParams_Ctor(void *);
extern void CMoveToControllerParams_Ctor(void *);
extern void *Actor_FindNearestUsePoint(void *, void *);
extern void CMessageControllerParams_Ctor(void *);
extern void CAnimationControllerParams_Ctor(void *);
extern void CGradualLookAtControllerParams_Ctor(void *);
extern void ControllerParams_Dtor(void *);

typedef struct {
    s32 a, b, c;
} T78;

/* Message 0x4A: brings the player player to the nearest use point, plays 0x15, then tips the cow (message 0x5B) to
 * the right side. */
s32 CCowController_StartTipping(CCowController *self, void *player) {
    T78 *posPtr;
    u8 paramsBuf[0x10c];
    void *usePoint;
    CActor *cow;
    s32 coord;
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 *r5p;

    if (self->tipStarted == 0) {
        self->isBusy = 1;
        CControllerManager_KillChildren((u8 *) ((u8 *) self->actor) + 0xE0, self);
        self->tipSide = 1;
        CCoreStateControllerParams_Ctor(paramsBuf + 0x20);
        ((CCoreStateControllerParams *) (paramsBuf + 0x20))->menuState = 0;
        Actor_PushController(player, 0x26, paramsBuf + 0x20, self);
        CMoveToControllerParams_Ctor(paramsBuf + 0x3c);
        *(s32 *) (paramsBuf + 0x0)                                     = 0x3000;
        *(s32 *) (paramsBuf + 0x4)                                     = 0x3000;
        ((CMoveToControllerParams *) (paramsBuf + 0x3C))->stopDistance = 0x3000;
        usePoint = Actor_FindNearestUsePoint(self->actor, (u8 *) player + 0x78);
        if (usePoint != NULL) {
            coord                                                     = *(s32 *) ((u8 *) usePoint + 4);
            *(s32 *) (paramsBuf + 0x8)                                = coord;
            ((CMoveToControllerParams *) (paramsBuf + 0x3C))->targetX = coord;
            coord                                                     = *(s32 *) ((u8 *) usePoint + 8);
            *(s32 *) (paramsBuf + 0xC)                                = coord;
            ((CMoveToControllerParams *) (paramsBuf + 0x3C))->targetY = coord;
            coord                                                     = *(s32 *) ((u8 *) usePoint + 0xC);
            *(s32 *) (paramsBuf + 0x10)                               = coord;
            ((CMoveToControllerParams *) (paramsBuf + 0x3C))->targetZ = coord;
            if (*(s16 *) ((u8 *) usePoint + 0x10) == 2) {
                self->tipSide = 0;
            }
        }
        CMessageControllerParams_Ctor(paramsBuf + 0x68);
        *(void **) (paramsBuf + 0x78)                              = ((CController *) self)->actor;
        ((CMessageControllerParams *) (paramsBuf + 0x68))->message = 0x5B;
        Actor_PushController(player, 0x21, paramsBuf + 0x68, 0);
        CAnimationControllerParams_Ctor(paramsBuf + 0x84);
        ((CAnimationControllerParams *) (paramsBuf + 0x84))->animId      = 0x15;
        ((CAnimationControllerParams *) (paramsBuf + 0x84))->targetActor = 0;
        Actor_PushController(player, 3, paramsBuf + 0x84, 0);
        CGradualLookAtControllerParams_Ctor(paramsBuf + 0xC0);
        cow                                                              = self->actor;
        posPtr                                                           = (T78 *) &cow->pos.x;
        posX                                                             = posPtr->a;
        *(s32 *) (paramsBuf + 0x14)                                      = posX;
        ((CGradualLookAtControllerParams *) (paramsBuf + 0xC0))->targetX = posX;
        posY                                                             = posPtr->b;
        *(s32 *) (paramsBuf + 0x18)                                      = posY;
        ((CGradualLookAtControllerParams *) (paramsBuf + 0xC0))->targetY = posY;
        posZ                                                             = posPtr->c;
        *(s32 *) (paramsBuf + 0x1C)                                      = posZ;
        ((CGradualLookAtControllerParams *) (paramsBuf + 0xC0))->targetZ = posZ;
        Actor_PushController(player, 0x10, paramsBuf + 0xC0, 0);
        Actor_PushController(player, 6, paramsBuf + 0x3C, 0);
        ControllerParams_Dtor(paramsBuf + 0xC0);
        ControllerParams_Dtor(paramsBuf + 0x84);
        ControllerParams_Dtor(paramsBuf + 0x68);
        ControllerParams_Dtor(paramsBuf + 0x3C);
        ControllerParams_Dtor(paramsBuf + 0x20);
    } else {
        CCoreStateControllerParams_Ctor(paramsBuf + 0xF0);
        ((CCoreStateControllerParams *) (paramsBuf + 0xF0))->menuState = 0;
        Actor_PushController(player, 0x26, paramsBuf + 0xF0, self);
        ControllerParams_Dtor(paramsBuf + 0xF0);
    }
    return 0;
}
