/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
typedef struct Vec2 {
    s32 x;
    s32 y;
} Vec2;
typedef struct Params {
    u8 unk0[0x20];
    s32 unk20;
    u8 unk24;
    u8 unk25[3];
} Params;
void CControllerManager_KillChildren(void *, void *);
s32 CControllerManager_HasController(void *, s32, void *);
void CRandomWalkControllerParams_Ctor(Params *);
void ControllerParams_Dtor(Params *);
void Actor_AddController(s32, s32, Params *, void *);
void CControllerManager_SendMessage(void *, s32, s32, s32);

/* Message 3: restarts the cow's slow walk, or sends message 3 back to the actor actor if it is already busy. */
s32 CCowController_RestartWander(CCowController *self, u8 *actor) {
    Params walkParams;
    volatile Vec2 speed;
    if (self->isWandering == 0 && self->waitTimer == 0) {
        CControllerManager_KillChildren((u8 *) (s32) self->actor + 0xe0, self);
        CRandomWalkControllerParams_Ctor(&walkParams);
        walkParams.unk24 = 0;
        speed.x          = 0x4CC;
        speed.y          = 0x4CC;
        walkParams.unk20 = 0x4CC;
        Actor_AddController((s32) self->actor, 10, &walkParams, self);
        self->isWandering = 1;
        ControllerParams_Dtor(&walkParams);
    } else if (CControllerManager_HasController((u8 *) (s32) self->actor + 0xe0, 3, self) == 0) {
        CControllerManager_SendMessage(actor + 0x128, 3, 0, 2);
    }
    return 0;
}
