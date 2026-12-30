/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    s32 v;
} T4;

void Actor_PushController();
u8 *Actor_FindNearestUsePoint();
void ControllerParams_Dtor(void *);
void CGradualLookAtControllerParams_Ctor(void *);
void CWaypointControllerParams_Ctor(void *);
void CAnimationControllerParams_Ctor(void *);
void CAttachObjectControllerParams_Ctor(void *);
void CWaitForControllerParams_Ctor(void *);
void CMessageControllerParams_Ctor(void *);
void CSFXControllerParams_Ctor(void *);
void Game_OpenMenu();
s32 Random_GetUpTo(s32);
s32 State_IsRainForecast(u8 *, T4);
extern u8 *gGame;
extern GameState *gState;

/* 10: the Sim sim consults the machine, which animates and hands over a paper (object 0x10); 0x35: opens CNoteMenu
 * with a prediction from text 0x935 on, 0x937/0x938 being tomorrow's weather. */
s32 CZoltronController_OnMessage(CZoltronController *self, s32 message, u8 *sim) {
    u8 scratch[4];   /* frame temps at sp+0x8 */
    T4 tomorrow;
    u8 params[0x194];
    s32 coord;
    s32 textId;
    CActor *e;
    u8 *usePoint;
    u8 *srcPos;

    switch (message) {
        case 0xa:
            CWaitForControllerParams_Ctor(params + 0x148);
            CMessageControllerParams_Ctor(params + 0x40);
            CAnimationControllerParams_Ctor(params + 0x5c);
            CGradualLookAtControllerParams_Ctor(params + 0x98);
            CWaypointControllerParams_Ctor(params + 0xc8);
            CAttachObjectControllerParams_Ctor(params + 0xfc);
            CSFXControllerParams_Ctor(params + 0x120);
            Actor_PushController(sim, 0x22, params + 0xfc, 0);
            ((CWaitForControllerParams *) (params + 0x148))->waitAnim = 0x2c;
            ((CWaitForControllerParams *) (params + 0x148))->duration = 0;
            Actor_PushController(sim, 8, params + 0x148, 0);
            *(u8 **) (params + 0x50)                                = *(u8 **) (((u8 *) self) + 4);
            ((CMessageControllerParams *) (params + 0x40))->message = 0x35;
            *(u8 **) (params + 0x58)                                = sim;
            Actor_PushController(sim, 0x21, params + 0x40, 0);
            ((CAnimationControllerParams *) (params + 0x5C))->animId  = 0x2b;
            *(u8 **) (params + 0x7c)                                  = sim;
            ((CAnimationControllerParams *) (params + 0x5C))->looping = 0;
            Actor_PushController(sim, 3, params + 0x5c, 0);
            *(s16 *) ((params + 0xf8) + 0x14) = 0x10;
            Actor_PushController(sim, 0x22, params + 0xfc, 0);
            *(s16 *) ((params + 0xf8) + 0x3a)                 = 0xe4;
            e                                                 = self->actor;
            srcPos                                            = (u8 *) &e->pos.x;
            coord                                             = e->pos.x;
            *(s32 *) (params + 0x4)                           = coord;
            ((CSFXControllerParams *) (params + 0x120))->posX = coord;
            coord                                             = *(s32 *) (srcPos + 4);
            *(s32 *) (params + 0x8)                           = coord;
            ((CSFXControllerParams *) (params + 0x120))->posY = coord;
            coord                                             = *(s32 *) (srcPos + 8);
            *(s32 *) (params + 0xc)                           = coord;
            ((CSFXControllerParams *) (params + 0x120))->posZ = coord;
            Actor_PushController(sim, 0x2d, params + 0x120, 0);
            ((CAnimationControllerParams *) (params + 0x5C))->animId = 0x15;
            *(u8 **) (params + 0x7c)                                 = sim;
            Actor_PushController(sim, 3, params + 0x5c, 0);
            *(s16 *) ((params + 0xf8) + 0x3a)                 = 0x26d;
            e                                                 = self->actor;
            srcPos                                            = (u8 *) &e->pos.x;
            coord                                             = e->pos.x;
            *(s32 *) (params + 0x10)                          = coord;
            ((CSFXControllerParams *) (params + 0x120))->posX = coord;
            coord                                             = *(s32 *) (srcPos + 4);
            *(s32 *) (params + 0x14)                          = coord;
            ((CSFXControllerParams *) (params + 0x120))->posY = coord;
            coord                                             = *(s32 *) (srcPos + 8);
            *(s32 *) (params + 0x18)                          = coord;
            ((CSFXControllerParams *) (params + 0x120))->posZ = coord;
            Actor_PushController(sim, 0x2d, params + 0x120, 0);
            *(u8 **) (params + 0x7c)                                 = *(u8 **) (((u8 *) self) + 4);
            ((CAnimationControllerParams *) (params + 0x5C))->animId = 0x29;
            ((CAnimationControllerParams *) (params + 0x5C))->unk_34 = 1;
            Actor_PushController(sim, 3, params + 0x5c, 0);
            *(s16 *) ((params + 0xf8) + 0x3a)                 = 0xcb;
            e                                                 = self->actor;
            srcPos                                            = (u8 *) &e->pos.x;
            coord                                             = e->pos.x;
            *(s32 *) (params + 0x1c)                          = coord;
            ((CSFXControllerParams *) (params + 0x120))->posX = coord;
            coord                                             = *(s32 *) (srcPos + 4);
            *(s32 *) (params + 0x20)                          = coord;
            ((CSFXControllerParams *) (params + 0x120))->posY = coord;
            coord                                             = *(s32 *) (srcPos + 8);
            *(s32 *) (params + 0x24)                          = coord;
            ((CSFXControllerParams *) (params + 0x120))->posZ = coord;
            Actor_PushController(sim, 0x2d, params + 0x120, 0);
            ((CAnimationControllerParams *) (params + 0x5C))->animId = 0x52;
            *(u8 **) (params + 0x7c)                                 = sim;
            Actor_PushController(sim, 3, params + 0x5c, 0);
            e                                                              = self->actor;
            srcPos                                                         = (u8 *) &e->pos.x;
            coord                                                          = e->pos.x;
            *(s32 *) (params + 0x28)                                       = coord;
            ((CGradualLookAtControllerParams *) (params + 0x98))->targetX  = coord;
            coord                                                          = *(s32 *) (srcPos + 4);
            *(s32 *) (params + 0x2c)                                       = coord;
            ((CGradualLookAtControllerParams *) (params + 0x98))->targetY  = coord;
            coord                                                          = *(s32 *) (srcPos + 8);
            *(s32 *) (params + 0x30)                                       = coord;
            ((CGradualLookAtControllerParams *) (params + 0x98))->targetZ  = coord;
            ((CGradualLookAtControllerParams *) (params + 0x98))->turnAnim = 7;
            Actor_PushController(sim, 0x10, params + 0x98, 0);
            usePoint                                                = Actor_FindNearestUsePoint(self->actor, sim + 0x78);
            coord                                                   = *(s32 *) (usePoint + 4);
            *(s32 *) (params + 0x34)                                = coord;
            ((CWaypointControllerParams *) (params + 0xC8))->unk_10 = coord;
            srcPos                                                  = usePoint + 4;
            coord                                                   = *(s32 *) (srcPos + 4);
            *(s32 *) (params + 0x38)                                = coord;
            ((CWaypointControllerParams *) (params + 0xC8))->unk_14 = coord;
            coord                                                   = *(s32 *) (srcPos + 8);
            *(s32 *) (params + 0x3c)                                = coord;
            ((CWaypointControllerParams *) (params + 0xC8))->unk_18 = coord;
            *(s32 *) scratch                                        = 0x1000;
            ((CWaypointControllerParams *) (params + 0xC8))->unk_2E = 1;
            *(s32 *) (params + 0x0)                                 = 0x1000;
            ((CWaypointControllerParams *) (params + 0xC8))->arrivalRadius = 0x1000;
            Actor_PushController(sim, 0x1b, params + 0xc8, 0);
            ControllerParams_Dtor(params + 0x120);
            ControllerParams_Dtor(params + 0xfc);
            ControllerParams_Dtor(params + 0xc8);
            ControllerParams_Dtor(params + 0x98);
            ControllerParams_Dtor(params + 0x5c);
            ControllerParams_Dtor(params + 0x40);
            ControllerParams_Dtor(params + 0x148);
            return 2;
        case 0x35:
            textId = Random_GetUpTo(0x1e) + 0x935;
            if ((u32) (textId - 0x937) <= 1) {
                tomorrow.v = gState->now;
                tomorrow.v = tomorrow.v + 0x15180;
                if (State_IsRainForecast(((u8 *) gState), tomorrow) != 0) {
                    textId = 0x937;
                } else {
                    textId = 0x938;
                }
            }
            Game_OpenMenu(gGame, 0x21, 1, textId, sim, 0);
            return 2;
        default:
            return 0;
    }
}
