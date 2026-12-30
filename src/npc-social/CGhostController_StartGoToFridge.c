/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern void *World_PickRandomActor(void *, void *, s32, s32);
extern void CControllerManager_KillByType(u8 *, s32, s32);
extern void CMessageControllerParams_Ctor(void *);
extern void Actor_PushController(void *, s32, void *, void *);
extern void CMoveToControllerParams_Ctor(void *);
extern void ControllerParams_Dtor(void *);

typedef struct {
    s32 id;
    s32 a;
    s32 b;
} TblEnt;

typedef struct {
    s32 a, b, c;
} T78;

extern void *gWorld;
extern TblEnt gFridgeObjects[];

/* Picks a nearby object at random; if it is a free fridge (table gFridgeObjects), the ghost goes there and sends
 * itself message 0x57. */
void CGhostController_StartGoToFridge(CGhostController *self) {
    u8 paramsBuf[0x5c];
    CActor *target;
    T78 *targetPos;
    u16 i;
    s32 found;
    s32 coord;
    u16 objectId;

    self->fridge = World_PickRandomActor(gWorld, self->actor, 0xB, -1);
    target       = self->fridge;
    if (target == NULL) {
        return;
    }
    if ((s32) target->user != 0) {
        return;
    }
    found    = 0;
    objectId = target->id;
    for (i = 0; gFridgeObjects[i].id != 0x14B; i++) {
        if (objectId == gFridgeObjects[i].id) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        return;
    }
    CControllerManager_KillByType(((u8 *) self->actor) + 0xE0, 10, 1);
    CMessageControllerParams_Ctor(paramsBuf + 0x14);
    *(void **) (paramsBuf + 0x2C)                              = *(void **) ((u8 *) ((CController *) self) + 0x40);
    ((CMessageControllerParams *) (paramsBuf + 0x14))->message = 0x57;
    *(void **) (paramsBuf + 0x24)                              = ((CController *) self)->actor;
    Actor_PushController(self->actor, 0x21, paramsBuf + 0x14, self);
    CMoveToControllerParams_Ctor(paramsBuf + 0x30);
    targetPos                                                      = (T78 *) &self->fridge->pos.x;
    coord                                                          = targetPos->a;
    *(s32 *) (paramsBuf + 0x8)                                     = coord;
    ((CMoveToControllerParams *) (paramsBuf + 0x30))->targetX      = coord;
    coord                                                          = targetPos->b;
    *(s32 *) (paramsBuf + 0xC)                                     = coord;
    ((CMoveToControllerParams *) (paramsBuf + 0x30))->targetY      = coord;
    coord                                                          = targetPos->c;
    *(s32 *) (paramsBuf + 0x10)                                    = coord;
    ((CMoveToControllerParams *) (paramsBuf + 0x30))->targetZ      = coord;
    *(s32 *) (paramsBuf + 0x0)                                     = 0xC000;
    *(s32 *) (paramsBuf + 0x4)                                     = 0xC000;
    ((CMoveToControllerParams *) (paramsBuf + 0x30))->stopDistance = 0xC000;
    Actor_PushController(self->actor, 6, paramsBuf + 0x30, self);
    ControllerParams_Dtor(paramsBuf + 0x30);
    ControllerParams_Dtor(paramsBuf + 0x14);
}
