/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern void *gPad;
extern GameWorld *gWorld;

s32 CControllerManager_GetTopType(u8 *p);
void CAnimationControllerParams_Ctor(u8 *p);
void Actor_PushController(u32 obj, s32 a, u8 *p, s32 b);
void ControllerParams_Dtor(u8 *p);

/* During the flight (+0x2C), the Left and Up keys make the player perform tricks 0x39 and 0x3A. */
void CSkyDiveController_Update(CSkyDiveController *self) {
    u8 paramsBuffer[0x78];
    s32 hero;

    if (self->isFlying == 0) {
        return;
    }
    hero = (s32) gWorld->player;
    if ((*(u16 *) ((u8 *) gPad + 6) & 0x20) != 0) {
        if (CControllerManager_GetTopType((u8 *) (hero + 0xE0)) == 8) {
            CAnimationControllerParams_Ctor(paramsBuffer);
            ((CAnimationControllerParams *) paramsBuffer)->animId = 0x39;
            Actor_PushController(hero, 3, paramsBuffer, 0);
            ControllerParams_Dtor(paramsBuffer);
            return;
        }
    }
    if ((*(u16 *) ((u8 *) gPad + 6) & 0x40) == 0) {
        return;
    }
    if (CControllerManager_GetTopType((u8 *) (hero + 0xE0)) != 8) {
        return;
    }
    CAnimationControllerParams_Ctor(paramsBuffer + 0x3C);
    ((CAnimationControllerParams *) (paramsBuffer + 0x3C))->animId = 0x3A;
    Actor_PushController(hero, 3, paramsBuffer + 0x3C, 0);
    ControllerParams_Dtor(paramsBuffer + 0x3C);
}
